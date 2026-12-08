"""Batch 20261207-022157-001-fase8-00394f98: hand-matched sources against the splat assembly."""
import subprocess
import sys
import unittest
from pathlib import Path

from tests.asm_support import ensure_asm as setUpModule  # noqa: F401

from decomp.tools import tool_paths

ROOT = Path(__file__).resolve().parents[1]
COMPILERS = tool_paths.compilers_dir()
HAND = """func_00394F98 func_00394FB0 func_00394FB8 func_00394FC0 func_00394FC8 func_00394FD0
func_00394FD8 func_00394FF0 func_00395008 func_0039A4F0 FUN_0039a510 FUN_0039a550 FUN_0039a590
FUN_0039a5c8 FUN_0039a600 FUN_0039a640 func_0039A6E0""".split()


@unittest.skipUnless(COMPILERS.is_dir(), "toolchain fixado ausente")
class Batch00394f98(unittest.TestCase):
    def test_hand_matched_sources_match_assembly(self):
        for name in HAND:
            with self.subTest(name=name):
                run = subprocess.run(
                    [sys.executable, "decomp/tools/diff_function.py", name, f"decomp/src/{name}.c"],
                    cwd=ROOT, capture_output=True, text=True, encoding="utf-8", errors="replace")
                self.assertEqual(run.returncode, 0, run.stdout + run.stderr)


if __name__ == "__main__":
    unittest.main()
