#!/usr/bin/env python3

from pathlib import Path
import importlib.util
import re
import subprocess
import sys
import tempfile
import unittest


ROOT = Path(__file__).resolve().parents[3]
SPEC = importlib.util.spec_from_file_location(
    "sync_agent_policies", ROOT / ".claude/scripts/sync_agent_policies.py"
)
SYNC = importlib.util.module_from_spec(SPEC)
assert SPEC.loader is not None
SPEC.loader.exec_module(SYNC)

CHECK_SPEC = importlib.util.spec_from_file_location(
    "check_agent_policies", ROOT / ".claude/scripts/check_agent_policies.py"
)
CHECK = importlib.util.module_from_spec(CHECK_SPEC)
assert CHECK_SPEC.loader is not None
CHECK_SPEC.loader.exec_module(CHECK)


class PolicySyncTests(unittest.TestCase):
    def test_canonical_policies_exist_and_no_retired_targets_remain(self) -> None:
        expected_policies = {
            "i18n-safety",
            "review-contract",
            "asset-ownership",
            "verification-authoring",
            "translation-integrity",
        }
        self.assertEqual(expected_policies, set(SYNC.TARGETS))
        for policy, targets in SYNC.TARGETS.items():
            self.assertTrue((ROOT / ".agents/policies" / f"{policy}.md").is_file())
            self.assertEqual([], targets)
            self.assertFalse(any(path.startswith((".claude/agents/",
                                                  ".claude/skills/",
                                                  ".opencode/",
                                                  ".pi/",
                                                  ".codex/"))
                                 for path in targets))

    def test_active_config_roots_are_scanned(self) -> None:
        relative_roots = {path.relative_to(ROOT).as_posix() for path in CHECK.CONFIG_ROOTS}
        self.assertEqual({".agents/policies", ".agents/skills"}, relative_roots)

    def test_replace_preserves_yaml_frontmatter(self) -> None:
        original = "---\nname: reviewer\n---\n\n# Title\n\n<!-- BEGIN GENERATED: p -->\nold\n<!-- END GENERATED: p -->\n"
        block = "<!-- BEGIN GENERATED: p -->\nnew\n<!-- END GENERATED: p -->"
        updated = SYNC.replace_block(original, "p", block)
        self.assertTrue(updated.startswith("---\nname: reviewer\n---\n"))
        self.assertIn("\n# Title\n", updated)
        self.assertIn("\nnew\n", updated)

    def test_replace_preserves_toml_string_delimiters(self) -> None:
        original = "developer_instructions = '''\n<!-- BEGIN GENERATED: p -->\nold\n<!-- END GENERATED: p -->\n'''\n"
        block = "<!-- BEGIN GENERATED: p -->\nnew\n<!-- END GENERATED: p -->"
        updated = SYNC.replace_block(original, "p", block)
        self.assertTrue(updated.startswith("developer_instructions = '''\n"))
        self.assertTrue(updated.endswith("\n'''\n"))

    def test_missing_block_is_rejected_instead_of_inserting_unsafely(self) -> None:
        with self.assertRaisesRegex(ValueError, "missing or malformed"):
            SYNC.replace_block("---\nname: x\n---\n", "p", "block")

    def test_multiline_static_translation_initializer_is_forbidden(self) -> None:
        unsafe = 'static const char *verbs[] = {\n    T_("open"), T_("spit")\n};'
        matches = [reason for pattern, reason in CHECK.FORBIDDEN.items()
                   if re.search(pattern, unsafe, re.MULTILINE | re.DOTALL)]
        self.assertIn("persistent static T_ initializer", matches)

    def test_markdown_bold_log_interpretation_ban_is_forbidden(self) -> None:
        unsafe = "Do **not** summarize, filter, or interpret script output."
        matches = [reason for pattern, reason in CHECK.FORBIDDEN.items()
                   if re.search(pattern, unsafe, re.MULTILINE | re.DOTALL)]
        self.assertIn("ban on required log interpretation", matches)


    def test_checker_rejects_forbidden_pattern_in_canonical_policy(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            policies = root / ".agents/policies"
            policies.mkdir(parents=True)
            for name in SYNC.TARGETS:
                (policies / f"{name}.md").write_text("# clean\n", encoding="utf-8")
            (policies / "i18n-safety.md").write_text(
                "Double T_() for Static Arrays\n", encoding="utf-8"
            )
            proc = subprocess.run(
                [sys.executable, str(ROOT / ".claude/scripts/check_agent_policies.py"),
                 "--root", str(root)],
                text=True, capture_output=True, check=False,
            )
        self.assertNotEqual(0, proc.returncode, proc.stdout + proc.stderr)
        self.assertIn(".agents/policies/i18n-safety.md", proc.stderr)

    def test_checker_propagates_nonzero_sync_exit_on_missing_policy(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            policies = root / ".agents/policies"
            policies.mkdir(parents=True)
            for name in list(SYNC.TARGETS)[1:]:
                (policies / f"{name}.md").write_text("# clean\n", encoding="utf-8")
            proc = subprocess.run(
                [sys.executable, str(ROOT / ".claude/scripts/check_agent_policies.py"),
                 "--root", str(root)],
                text=True, capture_output=True, check=False,
            )
        self.assertNotEqual(0, proc.returncode, proc.stdout + proc.stderr)
        self.assertIn("sync_agent_policies.py failed", proc.stderr)


if __name__ == "__main__":
    unittest.main()
