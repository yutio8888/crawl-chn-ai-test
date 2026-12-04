#!/usr/bin/env python3
"""Negative-mutation coverage for the release artifact gate."""

from __future__ import annotations

import importlib.util
import os
import shutil
import stat
import struct
import subprocess
import sys
import tempfile
import unittest
import warnings
import zipfile
from pathlib import Path
from unittest import mock


ROOT = Path(__file__).resolve().parents[3]
SCRIPT = ROOT / ".claude/scripts/verify_release_artifacts.py"
SPEC = importlib.util.spec_from_file_location("verify_release_artifacts", SCRIPT)
assert SPEC and SPEC.loader
MODULE = importlib.util.module_from_spec(SPEC)
sys.modules[SPEC.name] = MODULE
SPEC.loader.exec_module(MODULE)

TAG = "0.35.0-zh1-1-001"
COMMIT = "a" * 40


class ReleaseArtifactTest(unittest.TestCase):
    def setUp(self) -> None:
        self.temp = tempfile.TemporaryDirectory()
        self.root = Path(self.temp.name)
        self.artifacts = self.root / "artifacts"
        self.artifacts.mkdir()
        self.source_root = self.root / "source"
        self.source_root.mkdir()
        self.dmg_fixtures = self.root / "dmg-fixtures"
        self.dmg_fixtures.mkdir()
        self.apksigner = self.root / "apksigner"
        self.apksigner.write_text("#!/bin/sh\nexit 0\n", encoding="utf-8")
        self.apksigner.chmod(0o755)
        base_rules = MODULE.artifact_rules(TAG)
        for rule in base_rules:
            for contract in rule.content_sources:
                source = self.source_root / contract.source
                source.parent.mkdir(parents=True, exist_ok=True)
                if not source.exists():
                    source.write_bytes(f"source:{contract.source}\n".encode())
        for relative in (
            "crawl-ref/source/dat/database/zh/messages.txt",
            "crawl-ref/source/dat/descript/zh/monsters.txt",
        ):
            source = self.source_root / relative
            source.parent.mkdir(parents=True, exist_ok=True)
            source.write_bytes(f"source:{relative}\n".encode())
        self.rules = MODULE.release_rules(TAG, self.source_root)
        self._write_valid_set()

    def tearDown(self) -> None:
        self.temp.cleanup()

    def _payloads(self, rule) -> dict[str, bytes]:
        payloads = {
            name: f"fixture:{name}\n".encode() for name in rule.required_files
        }
        for contract in rule.content_sources:
            payload = (self.source_root / contract.source).read_bytes()
            if contract.normalize_crlf:
                payload = payload.replace(b"\n", b"\r\n")
            payloads[contract.member] = payload
        return payloads

    def _write_zip(
        self,
        rule,
        payloads: dict[str, bytes],
        *,
        extra: list[tuple[str, bytes, int | None]] | None = None,
        mode_overrides: dict[str, int] | None = None,
    ) -> None:
        with zipfile.ZipFile(
            self.artifacts / rule.filename, "w", zipfile.ZIP_DEFLATED
        ) as archive:
            for name, payload in payloads.items():
                info = zipfile.ZipInfo(name)
                info.create_system = 3
                mode = (
                    stat.S_IFREG | 0o755
                    if name in rule.executable_files
                    else stat.S_IFREG | 0o644
                )
                if mode_overrides and name in mode_overrides:
                    mode = mode_overrides[name]
                info.external_attr = mode << 16
                archive.writestr(info, payload)
            for name, payload, mode in extra or []:
                info = zipfile.ZipInfo(name)
                if mode is not None:
                    info.create_system = 3
                    info.external_attr = mode << 16
                archive.writestr(info, payload)

    def _write_dmg_fixture(
        self,
        rule,
        payloads: dict[str, bytes],
        *,
        extra: list[tuple[str, bytes, int | None]] | None = None,
        mode_overrides: dict[str, int] | None = None,
    ) -> None:
        mounted = self.dmg_fixtures / f"{rule.filename}.mounted"
        if mounted.exists() or mounted.is_symlink():
            if mounted.is_dir() and not mounted.is_symlink():
                shutil.rmtree(mounted)
            else:
                mounted.unlink()
        mounted.mkdir()
        (self.artifacts / rule.filename).write_bytes(b"DMG fixture")

        entries = [
            (name, payload, None) for name, payload in payloads.items()
        ]
        entries.extend(extra or [])
        for name, payload, mode in entries:
            relative = Path(*Path(name.rstrip("/")).parts)
            target = mounted / relative
            is_directory = (
                name.endswith("/")
                or mode is not None and stat.S_IFMT(mode) == stat.S_IFDIR
            )
            if is_directory:
                target.mkdir(parents=True, exist_ok=True)
                continue
            target.parent.mkdir(parents=True, exist_ok=True)
            if mode is not None and stat.S_IFMT(mode) == stat.S_IFLNK:
                target.symlink_to(payload.decode())
                continue
            if mode is not None and stat.S_IFMT(mode) == stat.S_IFIFO:
                os.mkfifo(target)
                continue
            target.write_bytes(payload)
            effective_mode = mode
            if mode_overrides and name in mode_overrides:
                effective_mode = mode_overrides[name]
            if effective_mode is None:
                effective_mode = (
                    0o755 if name in rule.executable_files else 0o644
                )
            target.chmod(effective_mode & 0o777)

    def _validate_dmg_fixture(self, path, rule, source_root) -> None:
        if path.read_bytes() != b"DMG fixture":
            raise MODULE.ReleaseArtifactError(f"{path.name}: invalid DMG")
        mounted = self.dmg_fixtures / f"{rule.filename}.mounted"
        MODULE._validate_mounted_tree(path.name, mounted, rule, source_root)

    def _rewrite(
        self,
        rule,
        payloads,
        *,
        zip_extra=None,
        mode_overrides=None,
    ) -> None:
        if rule.archive_type == "zip":
            self._write_zip(
                rule,
                payloads,
                extra=zip_extra,
                mode_overrides=mode_overrides,
            )
        elif rule.archive_type == "dmg":
            self._write_dmg_fixture(
                rule,
                payloads,
                extra=zip_extra,
                mode_overrides=mode_overrides,
            )
        elif rule.archive_type == "apk":
            self._write_zip(
                rule,
                payloads,
                extra=zip_extra,
                mode_overrides=mode_overrides,
            )
        else:
            self.fail(f"unknown fixture archive type: {rule.archive_type}")

    def _write_valid_set(self) -> None:
        for rule in self.rules:
            self._rewrite(rule, self._payloads(rule))

    def _validate(
        self,
        *,
        tag=TAG,
        commit=COMMIT,
        source_root=None,
        real_dmg=False,
        real_apk_signature=False,
        dmg_evidence=None,
    ) -> None:
        original_validate_dmg = MODULE._validate_dmg
        original_validate_apk_signature = MODULE._validate_apk_signature
        if dmg_evidence is not None:
            MODULE._validate_dmg = self._forbid_local_dmg_validation
        elif not real_dmg:
            MODULE._validate_dmg = self._validate_dmg_fixture
        if not real_apk_signature:
            MODULE._validate_apk_signature = lambda path, apksigner: None
        try:
            MODULE.validate_release(
                self.artifacts,
                source_root or self.source_root,
                tag,
                commit,
                self.root / "SHA256SUMS",
                self.root / "RELEASE-MANIFEST.txt",
                self.apksigner,
                dmg_evidence,
            )
        finally:
            MODULE._validate_dmg = original_validate_dmg
            MODULE._validate_apk_signature = original_validate_apk_signature

    def _forbid_local_dmg_validation(self, path, rule, source_root) -> None:
        self.fail("evidence mode must not mount the DMG locally")

    def _dmg_rule(self):
        return next(item for item in self.rules if item.archive_type == "dmg")

    def _write_dmg_evidence(self, *, commit=COMMIT) -> Path:
        rule = self._dmg_rule()
        evidence = self.root / "evidence" / f"{rule.filename}.verification.txt"
        evidence.parent.mkdir(exist_ok=True)
        if evidence.exists():
            evidence.unlink()
        original_validate_dmg = MODULE._validate_dmg
        MODULE._validate_dmg = self._validate_dmg_fixture
        try:
            MODULE.verify_dmg(
                self.artifacts / rule.filename,
                self.source_root,
                TAG,
                commit,
                evidence,
            )
        finally:
            MODULE._validate_dmg = original_validate_dmg
        return evidence

    def assert_rejected(self, pattern: str, **kwargs) -> None:
        with self.assertRaisesRegex(MODULE.ReleaseArtifactError, pattern):
            self._validate(**kwargs)

    def test_valid_closed_world_set_and_deterministic_evidence(self) -> None:
        self._validate()
        first_checksums = (self.root / "SHA256SUMS").read_bytes()
        first_manifest = (self.root / "RELEASE-MANIFEST.txt").read_bytes()
        self._validate()
        self.assertEqual(first_checksums, (self.root / "SHA256SUMS").read_bytes())
        self.assertEqual(first_manifest, (self.root / "RELEASE-MANIFEST.txt").read_bytes())
        self.assertIn(TAG.encode(), first_manifest)
        self.assertIn(COMMIT.encode(), first_manifest)
        self.assertIn(
            b"Included: Windows Tiles; Windows Console; Linux Console x86_64; macOS Tiles; Android",
            first_manifest,
        )
        self.assertNotIn(b"Deferred:", first_manifest)
        self.assertEqual(5, len(first_checksums.splitlines()))

    def test_trunk_closed_world_set_and_evidence(self) -> None:
        for tag in ("0.35-trunk-001", "0.36-trunk-999"):
            with self.subTest(tag=tag):
                for artifact in self.artifacts.iterdir():
                    artifact.unlink()
                self.rules = MODULE.release_rules(tag, self.source_root)
                self._write_valid_set()
                self._validate(tag=tag)
                manifest = (self.root / "RELEASE-MANIFEST.txt").read_bytes()
                self.assertIn(tag.encode(), manifest)
                self.assertIn(b"Included: Windows Tiles; macOS Tiles; Android", manifest)
                self.assertIn(b"Deferred: Linux (CI build only)", manifest)
                self.assertEqual(3, len(self.rules))
                self.assertTrue(all(tag in rule.filename for rule in self.rules))
                extra = self.artifacts / f"stone_soup-{tag}-console-win32.zip"
                extra.write_bytes(b"unexpected console package")
                self.assert_rejected("artifact set mismatch", tag=tag)

    def test_trunk_macos_paths_and_stable_root_rejection(self) -> None:
        tag = "0.35-trunk-001"
        for artifact in self.artifacts.iterdir():
            artifact.unlink()
        self.rules = MODULE.release_rules(tag, self.source_root)
        self._write_valid_set()
        macos = next(rule for rule in self.rules if rule.archive_type == "dmg")
        self.assertEqual("Dungeon Crawl Stone Soup Trunk - Tiles.app", macos.root)
        self.assertIn(
            f"{macos.root}/Contents/MacOS/Dungeon Crawl Stone Soup Trunk - Tiles",
            macos.executable_files,
        )
        self._validate(tag=tag)
        mounted = self.dmg_fixtures / f"{macos.filename}.mounted"
        (mounted / macos.root).rename(mounted / "Dungeon Crawl Stone Soup - Tiles.app")
        self.assert_rejected("expected mounted root", tag=tag)

    def test_stable_release_scope_is_exactly_five_packages(self) -> None:
        self.assertEqual(5, len(self.rules))
        self.assertEqual(
            {
                f"stone_soup-{TAG}-tiles-win32.zip",
                f"stone_soup-{TAG}-console-win32.zip",
                f"stone_soup-{TAG}-console-linux-x86_64.zip",
                f"stone_soup-{TAG}-tiles-macosx.dmg",
                f"stone_soup-{TAG}-android.apk",
            },
            {rule.filename for rule in self.rules},
        )
        macos = next(
            rule for rule in self.rules if rule.filename.endswith("-macosx.dmg")
        )
        self.assertIn(
            "Dungeon Crawl Stone Soup - Tiles.app/Contents/Info.plist",
            macos.required_files,
        )
        android = next(
            rule for rule in self.rules if rule.archive_type == "apk"
        )
        self.assertIsNone(android.root)
        self.assertEqual("assets/dat", android.data_root)
        for abi in MODULE.ANDROID_ABIS:
            for library in MODULE.ANDROID_LIBRARIES:
                self.assertIn(f"lib/{abi}/{library}", android.required_files)

    def test_stable_revisions_use_their_own_console_root(self) -> None:
        for tag, major in (("0.34.1-zh5-1-021", "0.34"), ("0.35.2-zh2-7-999", "0.35")):
            with self.subTest(tag=tag):
                for artifact in self.artifacts.iterdir():
                    artifact.unlink()
                self.rules = MODULE.release_rules(tag, self.source_root)
                self._write_valid_set()
                self._validate(tag=tag)
                consoles = [rule.root for rule in self.rules if "-console-" in rule.filename]
                self.assertEqual([f"stone_soup-console-{major}"] * 2, consoles)

    def test_stable_console_packages_are_required(self) -> None:
        for rule in (item for item in self.rules if "-console-" in item.filename):
            with self.subTest(package=rule.filename):
                archive = self.artifacts / rule.filename
                archive.unlink()
                self.assert_rejected(f"missing=.*{rule.filename}")
                self._write_zip(rule, self._payloads(rule))

    def test_linux_console_requires_new_major_root_readme_and_executable_mode(self) -> None:
        rule = next(item for item in self.rules if item.filename.endswith("-linux-x86_64.zip"))
        payloads = self._payloads(rule)
        previous_root = {name.replace("stone_soup-console-0.35", "stone_soup-console-0.34"): data
                         for name, data in payloads.items()}
        self._write_zip(rule, previous_root)
        self.assert_rejected("outside expected root")

        readme = f"{rule.root}/README-linux.txt"
        self._write_zip(rule, {name: data for name, data in payloads.items() if name != readme})
        self.assert_rejected("missing required.*README-linux")
        self._write_zip(rule, {**payloads, readme: b"changed README"})
        self.assert_rejected("archived content differs.*README-linux")
        self._write_zip(rule, payloads, mode_overrides={f"{rule.root}/crawl": stat.S_IFREG | 0o644})
        self.assert_rejected("executable bit is missing")

    def test_tag_and_commit_identity_are_strict(self) -> None:
        for tag in (
            "0.34.1",
            "0.34.1-zh5",
            "0.34.1-zh5-0-001",
            "0.34.1-zh5-1-000",
            "0.34.1-zh5-1-1000",
            "v0.34.1-zh5-1-001",
            "0.35.0-zh0-1-001",
            "0.35.0-zh01-1-001",
            "0.35.0-zh1-01-001",
            "0.35.0-zh1-1-000",
            "0.35.0-zh1-1-1000",
            "0.35-trunk-000",
            "0.35-trunk-1",
            "0.35-trunk-1000",
            "0.35-trunk-001-1-gabcdef0",
        ):
            with self.subTest(tag=tag):
                self.assert_rejected("release tag", tag=tag)
        for commit in ("a" * 39, "A" * 40, "not-a-sha"):
            with self.subTest(commit=commit):
                self.assert_rejected("commit", commit=commit)

    def test_artifact_set_rejects_missing_unknown_and_directory(self) -> None:
        missing = self.artifacts / self.rules[0].filename
        missing.unlink()
        self.assert_rejected("artifact set mismatch")
        self._write_valid_set()
        (self.artifacts / "unexpected.zip").write_bytes(b"x")
        self.assert_rejected("artifact set mismatch")
        (self.artifacts / "unexpected.zip").unlink()
        (self.artifacts / "nested").mkdir()
        self.assert_rejected("unexpected directories")

    def test_artifact_set_rejects_symbolic_links(self) -> None:
        artifact = self.artifacts / self.rules[0].filename
        target = self.root / "outside.zip"
        artifact.replace(target)
        artifact.symlink_to(target)
        self.assert_rejected("symbolic links in artifact set")

    def test_artifact_set_rejects_special_files_and_missing_directory(self) -> None:
        fifo = self.artifacts / "fifo"
        os.mkfifo(fifo)
        self.assert_rejected("special entries in artifact set")
        fifo.unlink()
        missing = self.root / "missing-artifacts"
        original = self.artifacts
        self.artifacts = missing
        try:
            self.assert_rejected("artifact directory does not exist")
        finally:
            self.artifacts = original

    def test_source_root_rejects_missing_and_symbolic_link_directory(self) -> None:
        missing = self.root / "missing-source"
        self.assert_rejected("source root does not exist", source_root=missing)
        linked = self.root / "linked-source"
        linked.symlink_to(self.source_root, target_is_directory=True)
        self.assert_rejected("source root does not exist", source_root=linked)

    def test_every_required_file_has_missing_and_empty_mutations(self) -> None:
        for rule in self.rules:
            original = self._payloads(rule)
            for required in rule.required_files:
                with self.subTest(archive=rule.filename, required=required, mutation="missing"):
                    payloads = dict(original)
                    del payloads[required]
                    self._rewrite(rule, payloads)
                    self.assert_rejected("missing required file")
                    self._rewrite(rule, original)
                with self.subTest(archive=rule.filename, required=required, mutation="empty"):
                    payloads = dict(original)
                    payloads[required] = b""
                    self._rewrite(rule, payloads)
                    self.assert_rejected("required file is empty")
                    self._rewrite(rule, original)

    def test_every_content_source_has_identity_mutation(self) -> None:
        for rule in self.rules:
            original = self._payloads(rule)
            for contract in rule.content_sources:
                with self.subTest(archive=rule.filename, member=contract.member):
                    payloads = dict(original)
                    payloads[contract.member] = b"different but non-empty\n"
                    self._rewrite(rule, payloads)
                    self.assert_rejected("archived content differs")
                    self._rewrite(rule, original)

    def test_new_or_missing_zh_tree_members_fail_closed(self) -> None:
        new_source = (
            self.source_root
            / "crawl-ref/source/dat/database/zh/new-runtime-entry.txt"
        )
        new_source.write_bytes(b"new runtime entry\n")
        self.assert_rejected("missing required file")
        new_source.unlink()

        existing = (
            self.source_root / "crawl-ref/source/dat/descript/zh/monsters.txt"
        )
        original = existing.read_bytes()
        existing.unlink()
        self.assert_rejected("required ZH data tree is empty")
        existing.write_bytes(original)

    def test_zh_tree_rejects_symbolic_links(self) -> None:
        target = self.root / "zh-tree-target"
        target.write_bytes(b"target\n")
        linked = (
            self.source_root
            / "crawl-ref/source/dat/database/zh/symbolic-link.txt"
        )
        linked.symlink_to(target)
        self.assert_rejected("symbolic link in required ZH data tree")

    def test_archives_reject_unknown_zh_files_and_directories(self) -> None:
        for rule in self.rules:
            payloads = self._payloads(rule)
            unknown = f"{rule.data_root}/database/zh/unexpected.txt"
            self._rewrite(
                rule,
                payloads,
                zip_extra=[
                    (unknown, b"unexpected\n", stat.S_IFREG | 0o644)
                ],
            )
            with self.subTest(archive=rule.filename, kind="file"):
                self.assert_rejected("unexpected ZH archive file")
            self._rewrite(rule, payloads)

        zip_rule = self.rules[0]
        unknown_directory = f"{zip_rule.data_root}/database/zh/unexpected/"
        self._write_zip(
            zip_rule,
            self._payloads(zip_rule),
            extra=[(unknown_directory, b"", stat.S_IFDIR | 0o755)],
        )
        self.assert_rejected("unexpected ZH archive directory")

    def test_android_apk_rejects_missing_extra_and_empty_abis(self) -> None:
        rule = next(item for item in self.rules if item.archive_type == "apk")
        original = self._payloads(rule)

        missing = dict(original)
        del missing["lib/x86/libpcre.so"]
        self._rewrite(rule, missing)
        self.assert_rejected("missing required file")

        extra = dict(original)
        extra["lib/riscv64/libmain.so"] = b"unexpected ABI\n"
        self._rewrite(rule, extra)
        self.assert_rejected("Android ABI set mismatch")

        empty = dict(original)
        empty["lib/arm64-v8a/libmain.so"] = b""
        self._rewrite(rule, empty)
        self.assert_rejected("required file is empty")
        self._rewrite(rule, original)

    def test_android_apk_signature_is_verified_and_fail_closed(self) -> None:
        calls = []

        def signed_run(args, **kwargs):
            calls.append(args)
            return subprocess.CompletedProcess(args, 0, "Signer #1", "")

        with mock.patch.object(
            MODULE.subprocess, "run", side_effect=signed_run
        ):
            self._validate(real_apk_signature=True)
        android_name = f"stone_soup-{TAG}-android.apk"
        self.assertEqual(
            [
                str(self.apksigner),
                "verify",
                "--verbose",
                "--print-certs",
                str(self.artifacts / android_name),
            ],
            calls[0],
        )

        with mock.patch.object(
            MODULE.subprocess,
            "run",
            return_value=subprocess.CompletedProcess(
                [], 1, "", "DOES NOT VERIFY"
            ),
        ):
            self.assert_rejected(
                "Android APK signature is invalid",
                real_apk_signature=True,
            )

        self.apksigner.chmod(0o644)
        self.assert_rejected(
            "apksigner is missing or unsafe", real_apk_signature=True
        )

    def test_source_inputs_fail_closed_when_missing_empty_or_symlinked(self) -> None:
        contract = next(
            item for item in self.rules[0].content_sources
            if item.source == "LICENSE"
        )
        source = self.source_root / contract.source
        original = source.read_bytes()
        source.unlink()
        self.assert_rejected("required source file is missing or unsafe")
        source.write_bytes(b"")
        self.assert_rejected("required source file is empty")
        source.unlink()
        target = self.root / "source-target"
        target.write_bytes(original)
        source.symlink_to(target)
        self.assert_rejected("required source file is missing or unsafe")
        source.unlink()
        source.write_bytes(original)

    def test_android_aapt2_resource_case_variants_are_valid(self) -> None:
        rule = next(item for item in self.rules if item.archive_type == "apk")
        # Real optimized APKs use distinct paths referenced by resources.arsc.
        resources = {
            "res/2F.xml": b"first", "res/2f.xml": b"second",
            "res/BT.xml": b"third", "res/bT.xml": b"fourth",
            "res/bt.xml": b"fifth",
        }
        self._rewrite(rule, self._payloads(rule) | resources)
        self._validate()
        self.assertIn(rule.filename, (self.root / "SHA256SUMS").read_text())
        with zipfile.ZipFile(self.artifacts / rule.filename) as archive:
            for name, content in resources.items():
                self.assertEqual(archive.read(name), content)

    def test_apk_resource_case_exception_preserves_safety_boundaries(self) -> None:
        rule = next(item for item in self.rules if item.archive_type == "apk")
        payloads = self._payloads(rule) | {"res/2F.xml": b"first"}
        mutations = (
            ("duplicate archive member", "res/2F.xml", None),
            ("duplicate archive member", "res/2F.xml/", stat.S_IFDIR | 0o755),
            ("case-insensitive member collision", "res/2f.xml/", stat.S_IFDIR | 0o755),
            ("case-insensitive member collision", "RES/2f.xml", None),
            ("unsafe archive member", "res/../escape.xml", None),
            ("invalid archive member", "res//2f.xml", None),
            ("case-insensitive member collision", "res/2f.xml", stat.S_IFDIR | 0o755),
            ("case-insensitive member collision", "res/2f.xml", stat.S_IFLNK | 0o777),
            ("case-insensitive member collision", "res/2f.xml", stat.S_IFIFO | 0o644),
        )
        for pattern, name, mode in mutations:
            with self.subTest(member=name, mode=mode):
                with warnings.catch_warnings():
                    warnings.simplefilter("ignore", UserWarning)
                    self._rewrite(rule, payloads, zip_extra=[(name, b"x", mode)])
                self.assert_rejected(pattern)

        for first, second in (
            ("assets/extra.txt", "assets/EXTRA.txt"),
            ("lib/arm64-v8a/libmain.so", "lib/arm64-v8a/LIBMAIN.so"),
        ):
            with self.subTest(member=second):
                self._rewrite(
                    rule, self._payloads(rule) | {first: b"first"},
                    zip_extra=[(second, b"second", None)],
                )
                self.assert_rejected("case-insensitive member collision")

    def test_windows_resources_keep_case_insensitive_collision_gate(self) -> None:
        rule = next(item for item in self.rules if item.archive_type == "zip")
        self._rewrite(
            rule, self._payloads(rule) | {f"{rule.root}/res/2F.xml": b"first"},
            zip_extra=[(f"{rule.root}/res/2f.xml", b"second", None)],
        )
        self.assert_rejected("case-insensitive member collision")

    def test_zip_and_apk_member_safety_invariants_are_rejected(self) -> None:
        archive_rules = [
            rule
            for rule in self.rules
            if rule.archive_type in ("zip", "apk")
        ]
        self.assertEqual(
            {"zip", "apk"},
            {rule.archive_type for rule in archive_rules},
        )

        for rule in archive_rules:
            payloads = self._payloads(rule)
            prefix = rule.root or "assets"
            mutations = (
                ("unsafe archive member", [("../escape", b"x", None)]),
                ("unsafe archive member", [("/absolute", b"x", None)]),
                (
                    "unsafe archive member",
                    [(f"{prefix}/./file", b"x", None)],
                ),
                ("invalid archive member", [("bad\\path", b"x", None)]),
                (
                    "invalid archive member",
                    [(f"{prefix}//double", b"x", None)],
                ),
                (
                    "symbolic links",
                    [(f"{prefix}/link", b"target", stat.S_IFLNK | 0o777)],
                ),
                (
                    "special members",
                    [(f"{prefix}/fifo", b"", stat.S_IFIFO | 0o644)],
                ),
            )
            for pattern, extra in mutations:
                with self.subTest(
                    archive=rule.filename, invariant=pattern
                ):
                    self._rewrite(rule, payloads, zip_extra=extra)
                    self.assert_rejected(pattern)

            duplicate = rule.required_files[0]
            with warnings.catch_warnings():
                warnings.simplefilter("ignore", UserWarning)
                self._rewrite(
                    rule,
                    payloads,
                    zip_extra=[(duplicate, b"again", None)],
                )
            with self.subTest(
                archive=rule.filename, invariant="duplicate member"
            ):
                self.assert_rejected("duplicate archive member")

            collision = duplicate.swapcase()
            self._rewrite(
                rule,
                payloads,
                zip_extra=[(collision, b"again", None)],
            )
            with self.subTest(
                archive=rule.filename, invariant="case collision"
            ):
                self.assert_rejected("case-insensitive member collision")
            if rule.root is not None:
                self._rewrite(
                    rule,
                    payloads,
                    zip_extra=[("other-root/file", b"x", None)],
                )
                with self.subTest(
                    archive=rule.filename, invariant="single root"
                ):
                    self.assert_rejected("outside expected root")
            self._rewrite(rule, payloads)

    def test_dmg_mount_rejects_unsafe_members_and_outside_root(self) -> None:
        rule = next(item for item in self.rules if item.archive_type == "dmg")
        payloads = self._payloads(rule)
        mutations = (
            (
                "symbolic links",
                [(f"{rule.root}/link", b"target", stat.S_IFLNK | 0o777)],
            ),
            (
                "special mounted member",
                [(f"{rule.root}/fifo", b"", stat.S_IFIFO | 0o644)],
            ),
            (
                "outside expected root",
                [("other-root/file", b"x", stat.S_IFREG | 0o644)],
            ),
        )
        for pattern, extra in mutations:
            with self.subTest(pattern=pattern):
                self._rewrite(rule, payloads, zip_extra=extra)
                self.assert_rejected(pattern)
        self._rewrite(rule, payloads)

    def test_real_dmg_runner_validates_and_detaches(self) -> None:
        rule = next(item for item in self.rules if item.archive_type == "dmg")
        self._write_valid_set()
        mounted_fixture = self.dmg_fixtures / f"{rule.filename}.mounted"
        calls = []

        def fake_run(args, **kwargs):
            calls.append(args)
            if args[0] == "codesign":
                if args[1] == "--verify":
                    return subprocess.CompletedProcess(args, 0, "", "")
                return subprocess.CompletedProcess(
                    args, 0, "", "Signature=adhoc"
                )
            if args[1] == "attach":
                mount_root = Path(args[args.index("-mountpoint") + 1])
                shutil.copytree(mounted_fixture, mount_root, dirs_exist_ok=True)
                return subprocess.CompletedProcess(args, 0, "", "")
            mount_root = Path(args[-1])
            for child in mount_root.iterdir():
                if child.is_dir() and not child.is_symlink():
                    shutil.rmtree(child)
                else:
                    child.unlink()
            return subprocess.CompletedProcess(args, 0, "", "")

        with mock.patch.object(MODULE.subprocess, "run", side_effect=fake_run):
            self._validate(real_dmg=True)

        self.assertEqual(4, len(calls))
        self.assertEqual(
            ["hdiutil", "attach", "-nobrowse", "-readonly"], calls[0][:4]
        )
        self.assertEqual(
            ["codesign", "--verify", "--deep", "--strict", "--verbose=4"],
            calls[1][:5],
        )
        mount_root = Path(calls[0][calls[0].index("-mountpoint") + 1])
        self.assertEqual(
            rule.root,
            Path(calls[1][-1]).relative_to(mount_root).as_posix(),
        )
        self.assertEqual(["codesign", "--display", "--verbose=2"], calls[2][:3])
        self.assertEqual(["hdiutil", "detach", "-force"], calls[3][:3])

    def test_real_dmg_runner_rejects_non_ad_hoc_signature(self) -> None:
        rule = next(item for item in self.rules if item.archive_type == "dmg")
        self._write_valid_set()
        mounted_fixture = self.dmg_fixtures / f"{rule.filename}.mounted"
        calls = []

        def signed_run(args, **kwargs):
            calls.append(args)
            if args[0] == "codesign":
                if args[1] == "--verify":
                    return subprocess.CompletedProcess(args, 0, "", "")
                return subprocess.CompletedProcess(
                    args, 0, "", "Signature=Apple Development: test"
                )
            if args[1] == "attach":
                mount_root = Path(args[args.index("-mountpoint") + 1])
                shutil.copytree(mounted_fixture, mount_root, dirs_exist_ok=True)
                return subprocess.CompletedProcess(args, 0, "", "")
            mount_root = Path(args[-1])
            for child in mount_root.iterdir():
                if child.is_dir() and not child.is_symlink():
                    shutil.rmtree(child)
                else:
                    child.unlink()
            return subprocess.CompletedProcess(args, 0, "", "")

        with mock.patch.object(MODULE.subprocess, "run", side_effect=signed_run):
            self.assert_rejected(
                "does not have an ad-hoc code signature", real_dmg=True
            )

        self.assertEqual("codesign", calls[2][0])
        self.assertEqual("detach", calls[3][1])

    def test_real_dmg_runner_rejects_unknown_codesign_failure(self) -> None:
        rule = next(item for item in self.rules if item.archive_type == "dmg")
        self._write_valid_set()
        mounted_fixture = self.dmg_fixtures / f"{rule.filename}.mounted"
        calls = []

        def invalid_signature_run(args, **kwargs):
            calls.append(args)
            if args[0] == "codesign":
                return subprocess.CompletedProcess(
                    args, 1, "", "code has no resources but signature is invalid"
                )
            if args[1] == "attach":
                mount_root = Path(args[args.index("-mountpoint") + 1])
                shutil.copytree(mounted_fixture, mount_root, dirs_exist_ok=True)
                return subprocess.CompletedProcess(args, 0, "", "")
            mount_root = Path(args[-1])
            for child in mount_root.iterdir():
                if child.is_dir() and not child.is_symlink():
                    shutil.rmtree(child)
                else:
                    child.unlink()
            return subprocess.CompletedProcess(args, 0, "", "")

        with mock.patch.object(
            MODULE.subprocess, "run", side_effect=invalid_signature_run
        ):
            self.assert_rejected(
                "ad-hoc macOS application signature is invalid",
                real_dmg=True,
            )

        self.assertEqual("codesign", calls[1][0])
        self.assertEqual("detach", calls[2][1])

    def test_real_dmg_runner_rejects_attach_and_cleanup_failures(self) -> None:
        rule = next(item for item in self.rules if item.archive_type == "dmg")
        self._write_valid_set()
        calls = []

        def attach_failure(args, **kwargs):
            calls.append(args)
            return subprocess.CompletedProcess(args, 1, "", "bad image")

        with mock.patch.object(
            MODULE.subprocess, "run", side_effect=attach_failure
        ):
            self.assert_rejected("invalid DMG", real_dmg=True)
        self.assertEqual(2, len(calls))
        self.assertEqual("detach", calls[1][1])

        calls.clear()

        def detach_failure(args, **kwargs):
            calls.append(args)
            if args[0] == "codesign":
                return subprocess.CompletedProcess(
                    args, 1, "", "code object is not signed at all"
                )
            if args[1] == "attach":
                mount_root = Path(args[args.index("-mountpoint") + 1])
                mounted_fixture = self.dmg_fixtures / f"{rule.filename}.mounted"
                shutil.copytree(
                    mounted_fixture, mount_root, dirs_exist_ok=True
                )
                return subprocess.CompletedProcess(args, 0, "", "")
            return subprocess.CompletedProcess(args, 1, "", "busy")

        with mock.patch.object(
            MODULE.subprocess, "run", side_effect=detach_failure
        ):
            self.assert_rejected("hdiutil detach failed", real_dmg=True)
        self.assertEqual(3, len(calls))
        self.assertEqual("detach", calls[2][1])

    def test_dmg_only_runs_full_mac_checks_and_writes_bound_evidence(self) -> None:
        rule = self._dmg_rule()
        dmg = self.artifacts / rule.filename
        mounted_fixture = self.dmg_fixtures / f"{rule.filename}.mounted"
        evidence = self.root / "dmg.verification.txt"
        calls = []

        def fake_run(args, **kwargs):
            calls.append(args)
            if args[0] == "codesign":
                if args[1] == "--verify":
                    return subprocess.CompletedProcess(args, 0, "", "")
                return subprocess.CompletedProcess(
                    args, 0, "", "Signature=adhoc"
                )
            if args[1] == "attach":
                mount_root = Path(args[args.index("-mountpoint") + 1])
                shutil.copytree(mounted_fixture, mount_root, dirs_exist_ok=True)
                return subprocess.CompletedProcess(args, 0, "", "")
            mount_root = Path(args[-1])
            for child in mount_root.iterdir():
                if child.is_dir() and not child.is_symlink():
                    shutil.rmtree(child)
                else:
                    child.unlink()
            return subprocess.CompletedProcess(args, 0, "", "")

        with mock.patch.object(MODULE.subprocess, "run", side_effect=fake_run):
            MODULE.verify_dmg(dmg, self.source_root, TAG, COMMIT, evidence)

        self.assertEqual(
            [
                ("hdiutil", "attach"),
                ("codesign", "--verify"),
                ("codesign", "--display"),
                ("hdiutil", "detach"),
            ],
            [tuple(call[:2]) for call in calls],
        )
        digest = MODULE._sha256(dmg)
        self.assertEqual(
            "DCSS macOS DMG verification evidence v1\n"
            f"Release tag: {TAG}\n"
            f"Commit: {COMMIT}\n"
            f"File: {rule.filename}\n"
            f"SHA-256: {digest}\n"
            f"Verified: {MODULE.DMG_EVIDENCE_CHECKS}\n",
            evidence.read_text(encoding="utf-8"),
        )

        self._validate(dmg_evidence=evidence)
        self.assertIn(
            f"{digest}  {rule.filename}\n",
            (self.root / "SHA256SUMS").read_text(),
        )
        evidence_manifest = (self.root / "RELEASE-MANIFEST.txt").read_bytes()
        self._validate()
        self.assertEqual(
            evidence_manifest, (self.root / "RELEASE-MANIFEST.txt").read_bytes()
        )

    def test_dmg_only_failures_never_write_evidence(self) -> None:
        rule = self._dmg_rule()
        dmg = self.artifacts / rule.filename
        evidence = self.root / "dmg.verification.txt"

        def verify(path=dmg, *, tag=TAG, commit=COMMIT, validator=None):
            original_validate_dmg = MODULE._validate_dmg
            MODULE._validate_dmg = validator or self._validate_dmg_fixture
            try:
                MODULE.verify_dmg(path, self.source_root, tag, commit, evidence)
            finally:
                MODULE._validate_dmg = original_validate_dmg

        cases = []
        renamed = self.root / "stone_soup-other-tiles-macosx.dmg"
        shutil.copy2(dmg, renamed)
        cases.append(("DMG filename mismatch", {"path": renamed}))
        cases.append(("release tag", {"tag": "0.34.1-zh5"}))
        cases.append(("commit", {"commit": "A" * 40}))

        def mutate_payload(path, rule, source_root):
            path.write_bytes(path.read_bytes() + b"tampered")

        cases.append(
            ("DMG changed while it was being validated",
             {"validator": mutate_payload})
        )
        for pattern, kwargs in cases:
            with self.subTest(pattern=pattern):
                with self.assertRaisesRegex(MODULE.ReleaseArtifactError, pattern):
                    verify(**kwargs)
                self.assertFalse(evidence.exists())
        self._write_valid_set()

        mounted = self.dmg_fixtures / f"{rule.filename}.mounted"
        (mounted / rule.required_files[0]).unlink()
        with self.assertRaisesRegex(
            MODULE.ReleaseArtifactError, "missing required file"
        ):
            verify()
        self.assertFalse(evidence.exists())
        self._write_valid_set()

        outside = self.root / "outside.dmg"
        dmg.replace(outside)
        dmg.symlink_to(outside)
        with self.assertRaisesRegex(
            MODULE.ReleaseArtifactError, "not a regular file"
        ):
            verify()
        self.assertFalse(evidence.exists())
        dmg.unlink()
        outside.replace(dmg)

        evidence.write_text("stale\n", encoding="utf-8")
        with self.assertRaisesRegex(
            MODULE.ReleaseArtifactError, "evidence already exists"
        ):
            verify()
        self.assertEqual("stale\n", evidence.read_text(encoding="utf-8"))

    def test_dmg_evidence_mode_rejects_tampering_and_identity_drift(self) -> None:
        rule = self._dmg_rule()
        dmg = self.artifacts / rule.filename
        evidence = self._write_dmg_evidence()
        self._validate(dmg_evidence=evidence)
        valid = evidence.read_text(encoding="utf-8")

        original_dmg = dmg.read_bytes()
        dmg.write_bytes(original_dmg[:-1] + bytes([original_dmg[-1] ^ 1]))
        self.assert_rejected(
            "DMG SHA-256 does not match verification evidence",
            dmg_evidence=evidence,
        )
        dmg.write_bytes(original_dmg)

        other_tag = "0.35.0-zh1-1-002"
        mutations = (
            ("evidence tag mismatch",
             valid.replace(f"Release tag: {TAG}", f"Release tag: {other_tag}")),
            ("evidence commit mismatch",
             valid.replace(f"Commit: {COMMIT}", f"Commit: {'b' * 40}")),
            ("evidence filename mismatch",
             valid.replace(f"File: {rule.filename}",
                           f"File: {rule.filename.replace(TAG, other_tag)}")),
            ("evidence is malformed",
             valid.replace(f"File: {rule.filename}\n", "")),
            ("DMG SHA-256 does not match",
             valid.replace(MODULE._sha256(dmg), "0" * 64)),
            ("DMG SHA-256 does not match",
             valid.replace(MODULE._sha256(dmg), MODULE._sha256(dmg).upper())),
            ("evidence is malformed",
             valid.replace("evidence v1", "evidence v2")),
            ("evidence is malformed",
             valid.replace("Verified: hdiutil", "Verified: skipped hdiutil")),
            ("evidence is malformed", valid + "Extra: line\n"),
            ("evidence is malformed", valid.replace("\n", "\r\n")),
            ("evidence is malformed", valid.rstrip("\n")),
            ("evidence is malformed",
             valid + f"Release tag: {other_tag}\n"),
        )
        for pattern, text in mutations:
            with self.subTest(pattern=pattern, text=text):
                evidence.write_text(text, encoding="utf-8", newline="")
                self.assert_rejected(pattern, dmg_evidence=evidence)

        evidence.write_bytes(b"\xff\xfe")
        self.assert_rejected("evidence is unreadable", dmg_evidence=evidence)

        evidence.unlink()
        self.assert_rejected(
            "evidence is missing or unsafe", dmg_evidence=evidence
        )
        target = self.root / "evidence-target.txt"
        target.write_text(valid, encoding="utf-8")
        evidence.symlink_to(target)
        self.assert_rejected(
            "evidence is missing or unsafe", dmg_evidence=evidence
        )
        evidence.unlink()

        stale = self._write_dmg_evidence(commit="c" * 40)
        self.assert_rejected("evidence commit mismatch", dmg_evidence=stale)

    def test_dmg_evidence_mode_keeps_closed_world_and_other_platform_checks(
        self,
    ) -> None:
        evidence = self._write_dmg_evidence()
        moved = self.artifacts / evidence.name
        shutil.copy2(evidence, moved)
        self.assert_rejected("artifact set mismatch", dmg_evidence=moved)
        moved.unlink()

        for rule in self.rules:
            if rule.archive_type == "dmg":
                continue
            with self.subTest(archive=rule.filename):
                payloads = self._payloads(rule)
                changed = dict(payloads)
                changed[rule.content_sources[0].member if rule.content_sources
                        else rule.required_files[-1]] = b""
                self._rewrite(rule, changed)
                self.assertRaises(
                    MODULE.ReleaseArtifactError,
                    self._validate,
                    dmg_evidence=evidence,
                )
                self._rewrite(rule, payloads)

        with mock.patch.object(
            MODULE.subprocess,
            "run",
            return_value=subprocess.CompletedProcess([], 1, "", "DOES NOT VERIFY"),
        ):
            self.assert_rejected(
                "Android APK signature is invalid",
                real_apk_signature=True,
                dmg_evidence=evidence,
            )

    def test_cli_modes_reject_ambiguous_or_incomplete_arguments(self) -> None:
        rule = self._dmg_rule()
        base = [
            sys.executable, "-I", str(SCRIPT),
            "--source-root", str(self.source_root),
            "--tag", TAG, "--commit", COMMIT,
        ]
        release = [
            "--artifacts-dir", str(self.artifacts),
            "--checksums", str(self.root / "SHA256SUMS"),
            "--manifest", str(self.root / "RELEASE-MANIFEST.txt"),
            "--apksigner", str(self.apksigner),
        ]
        dmg_only = [
            "--dmg-only", str(self.artifacts / rule.filename),
            "--evidence-out", str(self.root / "out.txt"),
        ]
        for pattern, extra in (
            ("requires --evidence-out", dmg_only[:2]),
            ("cannot be combined", dmg_only + release[:2]),
            ("cannot be combined",
             dmg_only + ["--dmg-evidence", str(self.root / "e.txt")]),
            ("--evidence-out requires --dmg-only", release + dmg_only[2:]),
            ("release mode requires", release[:6]),
        ):
            with self.subTest(pattern=pattern):
                result = subprocess.run(
                    base + extra, capture_output=True, text=True, check=False
                )
                self.assertEqual(2, result.returncode, result.stderr)
                self.assertIn(pattern, result.stderr)
                self.assertFalse((self.root / "out.txt").exists())
                self.assertFalse((self.root / "SHA256SUMS").exists())

    def test_corrupt_archives_are_rejected(self) -> None:
        zip_rule = self.rules[0]
        zip_path = self.artifacts / zip_rule.filename
        with zipfile.ZipFile(zip_path) as archive:
            info = archive.getinfo(zip_rule.required_files[0])
        raw = bytearray(zip_path.read_bytes())
        name_length, extra_length = struct.unpack_from(
            "<HH", raw, info.header_offset + 26
        )
        data_offset = info.header_offset + 30 + name_length + extra_length
        raw[data_offset] ^= 0x01
        zip_path.write_bytes(raw)
        self.assert_rejected("corrupt ZIP member")
        self._rewrite(zip_rule, self._payloads(zip_rule))

        for rule in self.rules:
            with self.subTest(rule=rule.filename):
                (self.artifacts / rule.filename).write_bytes(b"not an archive")
                expected = {
                    "zip": "invalid ZIP",
                    "dmg": "invalid DMG",
                    "apk": "invalid APK",
                }[rule.archive_type]
                self.assert_rejected(expected)
                self._rewrite(rule, self._payloads(rule))

    def test_downstream_version_is_reported_as_final(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            copied = Path(directory) / "gen_ver.pl"
            shutil.copy2(ROOT / "crawl-ref/source/util/gen_ver.pl", copied)
            output = Path(directory) / "version.h"
            for tag in (TAG, "0.34.1-zh4"):
                with self.subTest(tag=tag):
                    (Path(directory) / "release_ver").write_text(
                        f"{tag}\n", encoding="utf-8"
                    )
                    subprocess.run(
                        ["perl", str(copied), str(output)],
                        cwd=directory,
                        check=True,
                        env={**os.environ, "PATH": os.environ["PATH"]},
                    )
                    generated = output.read_text(encoding="utf-8")
                    self.assertIn(
                        '#define CRAWL_VERSION_RELEASE VER_FINAL', generated
                    )
                    self.assertIn(
                        f'#define CRAWL_VERSION_SHORT "{tag}"', generated
                    )


if __name__ == "__main__":
    unittest.main()
