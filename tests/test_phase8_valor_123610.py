"""Value pilot 20261208-123610-001-fase8-valor: five most-called functions of 0x3c0..0x440 bytes."""
import re
import subprocess
import sys
import unittest
from pathlib import Path

from tests.asm_support import ensure_asm as setUpModule  # noqa: F401

from decomp.tools import tool_paths

ROOT = Path(__file__).resolve().parents[1]
LOT = "20261208-123610-001-fase8-valor"
MATCHED = ("FUN_001ac028", "FUN_001caf90", "FUN_0027c0a8")
# Blocked by tooling; a later pass may move them to C.
PENDING = ("FUN_00109f40", "FUN_001c87a0")
TOOLCHAIN = tool_paths.compilers_dir() / "ee-gcc2.95.3-136"


def table(path):
    lines = (ROOT / path).read_text(encoding="utf-8-sig").splitlines()
    return {c[0]: c[1:] for c in (l.split("\t") for l in lines if l and not l.startswith("#"))}


class LotTables(unittest.TestCase):
    def test_matched_are_listed_and_are_plain_c(self):
        listed = table("decomp/src/functions.tsv")
        skipped = table("docs/matching/skipped.tsv")
        for name in MATCHED:
            with self.subTest(name=name):
                self.assertIn(name, listed)
                self.assertNotIn(name, skipped)
                text = (ROOT / "decomp/src" / listed[name][2]).read_text(encoding="utf-8")
                self.assertIsNone(re.search(r"\b(__)?asm(__)?\b", text))

    def test_pending_are_in_c_or_skipped_with_reason(self):
        listed = table("decomp/src/functions.tsv")
        skipped = table("docs/matching/skipped.tsv")
        for name in PENDING:
            with self.subTest(name=name):
                if name in listed:
                    self.assertNotIn(name, skipped)
                else:
                    batch, reason, category = skipped[name][:3]
                    self.assertTrue(batch >= LOT, batch)
                    self.assertGreaterEqual(len(reason), 15)
                    self.assertTrue(category)

    @unittest.skipUnless(TOOLCHAIN.is_dir(), "toolchain fixado indisponível")
    def test_matched_reproduce_the_splat_assembly(self):
        listed = table("decomp/src/functions.tsv")
        for name in MATCHED:
            with self.subTest(name=name):
                result = subprocess.run(
                    [sys.executable, "decomp/tools/diff_function.py", name, f"decomp/src/{listed[name][2]}",
                     "--workdir", "local-data/build/test-lot-123610"],
                    cwd=ROOT, capture_output=True, text=True, encoding="utf-8", errors="replace")
                self.assertEqual(result.returncode, 0, result.stdout[-2000:] + result.stderr[-2000:])


if __name__ == "__main__":
    unittest.main()
