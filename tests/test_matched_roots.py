"""Hand-matched game-logic roots compile byte for byte with the pinned toolchain."""
from __future__ import annotations

import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

from tests.asm_support import ensure_asm as setUpModule  # noqa: F401

from decomp.tools import tool_paths

ROOT = Path(__file__).resolve().parents[1]
COMPILERS = tool_paths.compilers_dir()
# Raízes casadas à mão (Fase 6) e o número mínimo de destinos propagados de cada uma.
ROOTS = {"FUN_00326e38": 5, "FUN_0038acf0": 67}


def listed() -> dict[str, str]:
    rows = {}
    for raw in (ROOT / "decomp/src/functions.tsv").read_text(encoding="utf-8-sig").splitlines():
        cols = raw.split("#", 1)[0].split()
        if cols:
            rows[cols[0]] = cols[3]
    return rows


def propagated() -> dict[str, list[str]]:
    out: dict[str, list[str]] = {}
    for raw in (ROOT / "decomp/src/propagation.tsv").read_text(encoding="utf-8-sig").splitlines():
        cols = raw.split("#", 1)[0].split()
        if cols:
            out.setdefault(cols[1], []).append(cols[0])
    return out


class MatchedRootTests(unittest.TestCase):
    def test_roots_are_listed_and_propagated(self):
        rows, prop = listed(), propagated()
        for root, minimum in ROOTS.items():
            with self.subTest(root=root):
                self.assertEqual(rows.get(root), f"{root}.c")
                self.assertNotIn(root, {d for ds in prop.values() for d in ds})
                dests = prop.get(root, [])
                self.assertGreaterEqual(len(dests), minimum)
                for dest in dests:
                    self.assertIn(dest, rows)
                    self.assertTrue((ROOT / "decomp/src" / rows[dest]).is_file())

    @unittest.skipUnless(COMPILERS.is_dir(), "toolchain fixado ausente")
    def test_roots_compile_byte_identical(self):
        for root in ROOTS:
            with self.subTest(root=root), tempfile.TemporaryDirectory() as temp:
                result = subprocess.run(
                    [sys.executable, str(ROOT / "decomp/tools/diff_function.py"), root,
                     str(ROOT / "decomp/src" / f"{root}.c"), "--workdir", temp],
                    cwd=ROOT, capture_output=True, text=True, encoding="utf-8", errors="replace")
                self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
                self.assertNotIn("DIFERE", result.stdout)


if __name__ == "__main__":
    unittest.main()
