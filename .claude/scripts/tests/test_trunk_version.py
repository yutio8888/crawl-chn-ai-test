#!/usr/bin/env python3
"""Version regression tests; all tag writes stay in disposable /tmp repos."""

from __future__ import annotations

import os
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
ENSURE = ROOT / '.claude/scripts/ensure_version_info.sh'
SOURCE = ROOT / 'crawl-ref/source'


class TrunkVersionTest(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory(prefix='trunk-version-', dir='/tmp')
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.repo = self.root / 'repo'
        self.repo.mkdir()
        self.source = self.repo / 'crawl-ref/source'
        self.util = self.source / 'util'
        self.util.mkdir(parents=True)
        shutil.copy2(SOURCE / 'util/gen_ver.pl', self.util)
        shutil.copy2(SOURCE / 'Makefile', self.source)
        # Retain the actual version rules, without C++ build dependencies.
        (self.source / 'Makefile.obj').write_text('OBJECTS =\n')
        (self.source / 'main.cc').touch()
        (self.util / 'release_ver').write_text('0.34.1-zh5-1-001\n')
        self.env = os.environ.copy()
        for key in ('GITHUB_REF_TYPE', 'GITHUB_REF_NAME', 'GITHUB_SHA',
                    'GIT_DESCRIBE_FLAGS', 'GIT_DIR', 'GIT_WORK_TREE'):
            self.env.pop(key, None)
        self.env.update(GIT_CONFIG_NOSYSTEM='1', GIT_CONFIG_GLOBAL=os.devnull)
        self.git('init', '-q')
        self.git('config', 'user.name', 'Version test')
        self.git('config', 'user.email', 'version@example.invalid')
        self.git('add', '.')
        self.git('commit', '-qm', 'base')
        self.alpha_commit = self.git('rev-parse', 'HEAD').strip()
        self.remote = self.root / 'origin.git'
        self.run_cmd(['git', 'init', '-q', '--bare', str(self.remote)])
        self.git('remote', 'add', 'origin', str(self.remote))

    def run_cmd(self, args, *, cwd=None, env=None, ok=True):
        result = subprocess.run(args, cwd=cwd or self.repo,
                                env=env or self.env, text=True,
                                stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        if ok:
            self.assertEqual(0, result.returncode, result.stdout + result.stderr)
        else:
            self.assertNotEqual(0, result.returncode, result.stdout + result.stderr)
        return result

    def git(self, *args):
        return self.run_cmd(['git', *args]).stdout

    def tag(self, name, *, annotated=True):
        args = ['tag', '-a', name, '-m', name] if annotated else ['tag', name]
        self.git(*args)
        self.git('push', '-q', 'origin', f'refs/tags/{name}')

    def commit(self):
        self.git('commit', '--allow-empty', '-qm', 'development')
        return self.git('rev-parse', 'HEAD').strip()

    def alpha(self):
        self.tag('0.35-a0')
        return self.commit()

    def dated_git(self, offset, *args):
        base = int(self.git('log', '-1', '--format=%ct', self.alpha_commit))
        stamp = f'@{base + offset} +0000'
        env = self.env.copy()
        env.update(GIT_AUTHOR_DATE=stamp, GIT_COMMITTER_DATE=stamp)
        return self.run_cmd(['git', *args], env=env).stdout

    def dated_commit(self, offset, message):
        self.dated_git(offset, 'commit', '--allow-empty', '-qm', message)
        return self.git('rev-parse', 'HEAD').strip()

    def merged_new_alpha_history(self):
        """chn-trunk shape on which `git describe --abbrev=0` picks 0.35-a0.

        Upstream x and y share a committer date. The earlier sync merge queues
        x before y, so describe pops x without 0.36-a0's reachability flag and
        charges x, 0.35-a0 and the base commits to 0.36-a0's depth estimate.
        """
        for offset in range(1, 5):
            self.dated_commit(offset, f'base {offset}')
        self.git('branch', 'trunk')
        self.dated_commit(10, 'upstream 0.35-a0')
        self.tag('0.35-a0')
        self.dated_commit(20, 'upstream')
        self.dated_commit(30, 'upstream x')
        self.git('branch', 'synced')
        self.dated_commit(30, 'upstream y, same committer date as x')
        self.dated_commit(40, 'upstream')
        new_alpha = self.dated_commit(100, 'upstream 0.36-a0')
        self.tag('0.36-a0')
        self.git('checkout', '-q', 'trunk')
        self.dated_commit(15, 'trunk before the new alpha')
        self.dated_commit(25, 'trunk before the new alpha')
        self.dated_git(50, 'merge', '-q', '--no-ff', '--no-edit', 'synced')
        self.dated_commit(60, 'trunk before the new alpha')
        self.dated_git(110, 'merge', '-q', '--no-ff', '--no-edit', '0.36-a0')
        head = self.dated_commit(120, 'trunk after the new alpha')
        return new_alpha, head

    def ensure(self, tag=None, *, commit=None, ok=True, fetch=False):
        env = self.env.copy()
        env['GITHUB_REF_TYPE'] = 'tag' if tag else 'branch'
        if tag:
            env.update(GITHUB_REF_NAME=tag,
                       GITHUB_SHA=commit or self.git('rev-parse', 'HEAD').strip())
        result = self.run_cmd(['bash', str(ENSURE),
                               *(['--fetch-upstream-tags'] if fetch else [])],
                              env=env, ok=ok)
        return result

    def generate(self, *, ok=True):
        self.run_cmd(['perl', 'util/gen_ver.pl', 'build.h'], cwd=self.source, ok=ok)
        return (self.source / 'build.h').read_text() if ok else ''

    def assert_version(self, expected):
        self.ensure()
        self.assertEqual(expected, (self.util / 'release_ver').read_text().strip())
        header = self.generate()
        self.assertIn('#define CRAWL_VERSION_RELEASE VER_ALPHA', header)
        self.assertIn(f'#define CRAWL_VERSION_LONG "{expected}"', header)
        short = expected.split('-g')[0].rsplit('-', 1)[0] if '-g' in expected else expected
        self.assertIn(f'#define CRAWL_VERSION_SHORT "{short}"', header)

    def test_alpha_development_ignores_upstream_final_and_legacy_zh_tags(self):
        commit = self.alpha()
        self.tag('0.34.1-zh4')
        self.tag('0.35.0')
        expected = self.git('describe', '--match', '*-a[0-9]*').strip()
        self.assertRegex(expected, r'^0\.35-a0-1-g[0-9a-f]+$')
        self.assertTrue(commit.startswith(expected.split('-g')[1]))
        self.assert_version(expected)

    def test_stable_zh_tag_accepts_upstream_034(self):
        self.tag('0.34-a0')
        self.commit()
        tag = '0.34.1-zh5-1-011'
        self.tag(tag)
        self.ensure(tag)
        self.assertEqual(tag + '\n', (self.util / 'release_ver').read_text())

    def test_stable_035_exact_version_in_make_perl_and_android(self):
        self.alpha()
        self.tag('0.35.0')
        self.commit()
        tag = '0.35.0-zh1-1-001'
        self.tag(tag)
        self.ensure(tag)
        self.assertEqual(tag + '\n', (self.util / 'release_ver').read_text())
        self.assertEqual(tag, self.git('describe', '--exact-match').strip())
        header = self.generate()
        self.assertIn('CRAWL_VERSION_MAJOR "0.35"', header)
        self.assertIn('CRAWL_VERSION_RELEASE VER_FINAL', header)
        self.assertIn(f'CRAWL_VERSION_SHORT "{tag}"', header)
        self.assertIn(f'CRAWL_VERSION_LONG "{tag}"', header)

        template = self.source / 'android-project/app/build.gradle.in'
        template.parent.mkdir(parents=True)
        shutil.copy2(SOURCE / 'android-project/app/build.gradle.in', template)
        self.run_cmd(['make', '-j4', 'ANDROID=147', 'TILES=y', 'NPROC=4',
                      'android-project/app/build.gradle'], cwd=self.source)
        config = template.with_suffix('').read_text()
        self.assertIn('applicationId = "org.develz.crawl"', config)
        self.assertIn('crawlAppName: "Dungeon Crawl Stone Soup"', config)
        self.assertIn(f'versionName = "{tag}"', config)

    def test_stable_zh_tag_rejects_trunk_before_version_write(self):
        self.alpha()
        tag = '0.34.1-zh5-1-012'
        self.tag(tag)
        (self.util / 'release_ver').write_text('sentinel\n')
        result = self.ensure(tag, ok=False)
        self.assertIn('stable zh release requires upstream 0.34', result.stderr)
        self.assertEqual('sentinel\n', (self.util / 'release_ver').read_text())

    def test_exact_trunk_tag_restores_annotated_identity(self):
        commit = self.alpha()
        tag = '0.35-trunk-001'
        self.tag(tag)
        self.git('update-ref', f'refs/tags/{tag}', commit)
        self.ensure(tag)
        self.assertEqual('tag', self.git('cat-file', '-t', tag).strip())
        self.assert_version(tag)

    def test_trunk_followup_in_detached_checkout_and_recursive_make(self):
        self.alpha()
        self.tag('0.35-trunk-001')
        commit = self.commit()
        self.git('checkout', '--detach', '-q', commit)
        expected = self.git('describe', '--match', '*-trunk-*').strip()
        self.assertRegex(expected, r'^0\.35-trunk-001-1-g[0-9a-f]+$')
        self.assert_version(expected)
        (self.source / 'build.h').unlink()
        # Actual Makefile -> gen_ver.pl, and a recursive make reading the same
        # Makefile. No compile recipes are invoked.
        (self.source / 'probe.mk').write_text(
            'probe: build.h\n\t@echo SRC=$(SRC_VERSION) TAG=$(RECENT_TAG)\n'
            'recursive:\n\t+$(MAKE) -f Makefile -f probe.mk -o main.cc probe\n')
        result = self.run_cmd(['make', '-j4', '-f', 'Makefile', '-f', 'probe.mk',
                               'recursive', 'NO_PKGCONFIG=y', 'OBJECTS='], cwd=self.source)
        self.assertIn(f'SRC={expected} TAG=0.35-trunk-001', result.stdout)
        self.assertIn(f'CRAWL_VERSION_LONG "{expected}"',
                      (self.source / 'build.h').read_text())

    def test_android_build_parameters_and_version_identity(self):
        self.alpha()
        self.tag('0.35-trunk-001')
        header = self.generate()
        template = self.source / 'android-project/app/build.gradle.in'
        template.parent.mkdir(parents=True)
        shutil.copy2(SOURCE / 'android-project/app/build.gradle.in', template)
        self.run_cmd(['make', '-j4', 'ANDROID=147', 'TILES=y', 'NPROC=4',
                      'ANDROID_APPLICATION_ID=org.develz.crawl.trunk',
                      'ANDROID_APP_NAME=Dungeon Crawl Stone Soup Trunk',
                      'android-project/app/build.gradle'], cwd=self.source)
        config = template.with_suffix('').read_text()
        self.assertIn('applicationId = "org.develz.crawl.trunk"', config)
        self.assertIn('crawlAppName: "Dungeon Crawl Stone Soup Trunk"', config)
        self.assertIn("arguments '-j4'", config)
        self.assertIn('versionName = "0.35-trunk-001"', config)
        self.assertIn('CRAWL_VERSION_LONG "0.35-trunk-001"', header)
        self.assertIn('compileSdk = 36', config)
        self.assertIn('targetSdkVersion 36', config)
        self.assertIn('sourceCompatibility JavaVersion.VERSION_21', config)

    def test_trunk_major_mismatch_is_rejected(self):
        self.alpha()
        self.tag('0.36-trunk-001')
        result = self.ensure('0.36-trunk-001', ok=False)
        self.assertIn('differs from upstream 0.35-a0', result.stderr)

    def test_merged_new_alpha_wins_over_git_describe_depth_heuristic(self):
        new_alpha, head = self.merged_new_alpha_history()
        self.run_cmd(['git', 'merge-base', '--is-ancestor', '0.35-a0', new_alpha])
        self.assertLess(int(self.git('rev-list', '--count', 'HEAD', '^0.36-a0')),
                        int(self.git('rev-list', '--count', 'HEAD', '^0.35-a0')))
        # Native `git describe` tie-breaking on equal committer dates varies
        # across Git versions (e.g., Git 2.39 returns 0.35-a0 here while
        # Git 2.56 returns 0.36-a0); version-independent describe divergence
        # is asserted in test_highest_reachable_alpha_wins_when_lower_alpha_is_closer_by_describe.

        # Noise: reachable lightweight and non-standard alpha names, plus a
        # higher annotated alpha that is not reachable from the candidate.
        self.tag('0.99-a0', annotated=False)
        self.tag('0.99-a0-extra')
        self.tag('1.0-a0x')
        self.git('checkout', '-q', '-b', 'unmerged', new_alpha)
        self.commit()
        self.tag('0.98-a0')
        self.git('checkout', '-q', 'trunk')
        self.assertEqual('commit', self.git('cat-file', '-t', '0.99-a0').strip())

        self.tag('0.36-trunk-001')
        self.ensure('0.36-trunk-001', commit=head)
        self.assertEqual('0.36-trunk-001\n', (self.util / 'release_ver').read_text())
        self.assert_version('0.36-trunk-001')

        self.commit()
        tag = '0.35-trunk-016'
        self.tag(tag)
        (self.util / 'release_ver').write_text('sentinel\n')
        result = self.ensure(tag, ok=False)
        self.assertIn('trunk major version 0.35 differs from upstream 0.36-a0',
                      result.stderr)
        self.assertEqual('sentinel\n', (self.util / 'release_ver').read_text())

    def test_highest_reachable_alpha_wins_when_lower_alpha_is_closer_by_describe(self):
        # Guarantee git describe picks the lower alpha by genuine commit
        # distance on every Git version, while ensure_version_info.sh still
        # resolves the highest reachable annotated alpha tag.
        base_branch = self.git('rev-parse', '--abbrev-ref', 'HEAD').strip()
        self.tag('0.35-a0')
        self.git('checkout', '-q', '-b', 'alpha36')
        self.commit()
        self.tag('0.36-a0')
        self.git('checkout', '-q', base_branch)
        for _ in range(5):
            self.commit()
        self.tag('0.35-a1')
        self.git('merge', '-q', '--no-ff', '--no-edit', 'alpha36')
        head = self.commit()

        self.assertLess(int(self.git('rev-list', '--count', 'HEAD', '^0.35-a1')),
                        int(self.git('rev-list', '--count', 'HEAD', '^0.36-a0')))
        self.assertEqual('0.35-a1', self.git(
            'describe', '--abbrev=0', '--match', '*-a[0-9]*', 'HEAD').strip())

        self.tag('0.36-trunk-001')
        self.ensure('0.36-trunk-001', commit=head)
        self.assertEqual('0.36-trunk-001\n', (self.util / 'release_ver').read_text())
        self.assert_version('0.36-trunk-001')

        self.commit()
        self.tag('0.35-trunk-016')
        result = self.ensure('0.35-trunk-016', ok=False)
        self.assertIn('trunk major version 0.35 differs from upstream 0.36-a0',
                      result.stderr)

    def test_only_lightweight_or_nonstandard_alpha_tags_fail_closed(self):
        self.tag('0.99-a0', annotated=False)
        self.tag('0.99-a0-extra')
        self.tag('0.35-trunk-001')
        result = self.ensure('0.35-trunk-001', ok=False)
        self.assertIn('cannot find an annotated upstream alpha tag', result.stderr)
        result = self.ensure(ok=False)
        self.assertIn('cannot find an annotated upstream alpha tag for HEAD', result.stderr)
        self.assertEqual('0.34.1-zh5-1-001\n', (self.util / 'release_ver').read_text())
        result = self.run_cmd(['perl', 'util/gen_ver.pl', 'build.h'],
                              cwd=self.source, ok=False)
        self.assertIn("Can't find an annotated upstream alpha tag", result.stderr)

    def test_missing_alpha_fails_without_release_ver_fallback(self):
        self.tag('0.35-trunk-001')
        self.ensure('0.35-trunk-001', ok=False)
        self.ensure(ok=False)
        result = self.run_cmd(['perl', 'util/gen_ver.pl', 'build.h'],
                              cwd=self.source, ok=False)
        self.assertIn('git fetch upstream --tags', result.stderr)
        self.assertIn('ensure_version_info.sh --fetch-upstream-tags', result.stderr)
        self.assertEqual('0.34.1-zh5-1-001\n',
                         (self.util / 'release_ver').read_text())

    def test_tag_validation_remains_strict(self):
        self.alpha()
        self.tag('0.35-trunk-001', annotated=False)
        self.assertIn('must be annotated', self.ensure('0.35-trunk-001', ok=False).stderr)
        for tag in ('0.35-trunk-000', '0.35-trunk-1', '0.35-trunk-1000'):
            with self.subTest(tag=tag):
                self.ensure(tag, ok=False)
        self.ensure('0.35-trunk-001', commit='0' * 40, ok=False)

    def test_ci_upstream_fetch_is_fail_closed_and_uses_exact_refs(self):
        self.alpha()
        # Re-route only this temporary repo's upstream URL to its local origin.
        self.git('config', f'url.{self.remote}.insteadOf', 'https://github.com/crawl/crawl')
        self.git('tag', '-d', '0.35-a0')
        self.ensure(fetch=True)
        self.assertEqual('tag', self.git('cat-file', '-t', '0.35-a0').strip())
        self.git('push', '-q', 'origin', ':refs/tags/0.35-a0')
        self.assertIn('alpha tag list is empty', self.ensure(fetch=True, ok=False).stderr)
        self.git('config', '--unset', f'url.{self.remote}.insteadOf')
        self.git('config', f'url.{self.root / "missing"}.insteadOf', 'https://github.com/crawl/crawl')
        self.assertIn('failed to list upstream', self.ensure(fetch=True, ok=False).stderr)

    def test_upstream_tags_ignore_unavailable_initialized_submodule_commit(self):
        child = self.root / 'child'
        child.mkdir()
        child_remote = self.root / 'child.git'
        self.run_cmd(['git', 'init', '-q', str(child)])
        for key, value in (('user.name', 'Version test'),
                           ('user.email', 'version@example.invalid')):
            self.run_cmd(['git', 'config', key, value], cwd=child)
        self.run_cmd(['git', 'commit', '--allow-empty', '-qm', 'published'], cwd=child)
        self.run_cmd(['git', 'clone', '-q', '--bare', str(child), str(child_remote)])
        self.git('-c', 'protocol.file.allow=always', 'submodule', 'add',
                 '-q', str(child_remote), 'vendor')
        self.git('commit', '-qam', 'initialized submodule')
        self.tag('0.35-a0')
        self.git('push', '-q', 'origin', 'HEAD:refs/heads/main')

        checkouts = []
        for label in ('recursive', 'tags-only'):
            checkout = self.root / label
            self.run_cmd(['git', 'clone', '-q', '--branch', 'main',
                          str(self.remote), str(checkout)])
            self.run_cmd(['git', '-c', 'protocol.file.allow=always', 'submodule',
                          'update', '--init'], cwd=checkout)
            self.run_cmd(['git', 'config', 'fetch.recurseSubmodules', 'true'], cwd=checkout)
            self.run_cmd(['git', 'config', f'url.{self.remote}.insteadOf',
                          'https://github.com/crawl/crawl'], cwd=checkout)
            # Verify this is an initialized checkout, not just a .gitmodules fixture.
            self.assertTrue((checkout / 'vendor/.git').is_file())
            self.run_cmd(['git', 'rev-parse', '--verify', 'HEAD'], cwd=checkout / 'vendor')
            checkouts.append(checkout)

        self.run_cmd(['git', 'commit', '--allow-empty', '-qm', 'unpublished'], cwd=child)
        missing = self.run_cmd(['git', 'rev-parse', 'HEAD'], cwd=child).stdout.strip()
        self.run_cmd(['git', 'cat-file', '-e', missing], cwd=child_remote, ok=False)
        self.git('update-index', '--cacheinfo', f'160000,{missing},vendor')
        self.git('commit', '-qm', 'upstream references unavailable submodule commit')
        self.tag('0.35-a1')

        # Reproduce CI with the previous command, including its fail-closed error.
        old_helper = self.root / 'recursive-ensure.sh'
        old_helper.write_text(ENSURE.read_text().replace(' --no-recurse-submodules', ''))
        failed = self.run_cmd(['bash', str(old_helper), '--fetch-upstream-tags'],
                              cwd=checkouts[0], ok=False)
        self.assertIn(missing, failed.stderr)
        self.assertIn('not our ref', failed.stderr)
        self.assertIn('failed to fetch upstream alpha tags', failed.stderr)
        self.run_cmd(['bash', str(ENSURE), '--fetch-upstream-tags'], cwd=checkouts[1])
        self.assertEqual('tag', self.run_cmd(['git', 'cat-file', '-t', '0.35-a1'],
                                           cwd=checkouts[1]).stdout.strip())
        self.assertEqual('0.35-a0\n',
                         (checkouts[1] / 'crawl-ref/source/util/release_ver').read_text())

    def test_source_bundle_without_git_preserves_trunk_version(self):
        bundle = self.root / 'bundle'
        bundle.mkdir()
        shutil.copy2(self.util / 'gen_ver.pl', bundle)
        for version in ('0.35-trunk-001', '0.35-trunk-001-12-gabcdef0'):
            with self.subTest(version=version):
                (bundle / 'release_ver').write_text(version + '\n')
                self.run_cmd(['perl', './gen_ver.pl', 'build.h'], cwd=bundle)
                header = (bundle / 'build.h').read_text()
                self.assertIn('CRAWL_VERSION_RELEASE VER_ALPHA', header)
                self.assertIn('CRAWL_VERSION_SHORT "0.35-trunk-001"', header)
                self.assertIn(f'CRAWL_VERSION_LONG "{version}"', header)


if __name__ == '__main__':
    unittest.main()
