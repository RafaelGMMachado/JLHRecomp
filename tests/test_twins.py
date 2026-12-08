"""Regression tests for twin discovery and mechanical symbol substitution."""
from __future__ import annotations

import importlib.util
import json
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def load(name: str, path: Path):
    spec = importlib.util.spec_from_file_location(name, path)
    module = importlib.util.module_from_spec(spec)
    assert spec and spec.loader
    sys.modules[name] = module
    spec.loader.exec_module(module)
    return module


twins = load("find_twins_test", ROOT / "decomp/tools/find_twins.py")
propagate = load("propagate_test", ROOT / "decomp/tools/propagate.py")


class TwinTests(unittest.TestCase):
    def test_shape_normalizes_relocations_and_relative_local_branches(self):
        left = [(0x1000, "jal", "FUN_00002000"), (0x1004, "b", ".L00001000")]
        right = [(0x3000, "jal", "FUN_00004000"), (0x3004, "b", ".L00003000")]
        self.assertEqual(twins.shape(left)[0], twins.shape(right)[0])
        self.assertEqual(twins.shape(left)[1], ["FUN_00002000"])

    def test_catalog_groups_equivalent_members_and_excludes_jump_tables(self):
        with tempfile.TemporaryDirectory() as tmp:
            d = Path(tmp)
            asm = d / "asm.s"
            asm.write_text(
                "nonmatching FUN_00100000, 0x8\nglabel FUN_00100000\n"
                " /* 0 00100000 00000000 */ jal FUN_00101000\n"
                " /* 4 00100004 00000000 */ jr $ra\n"
                "nonmatching FUN_00100008, 0x8\nglabel FUN_00100008\n"
                " /* 8 00100008 00000000 */ jal FUN_00102000\n"
                " /* C 0010000C 00000000 */ jr $ra\n"
                "nonmatching FUN_00100010, 0x8\nglabel FUN_00100010\n"
                " /* 10 00100010 00000000 */ j jtbl_00103000\n"
                " /* 14 00100014 00000000 */ jr $ra\n", encoding="utf-8")
            census = d / "census.json"
            census.write_text(json.dumps({"functions": [
                {"name": n, "start": f"0x{a:08x}", "size": 8, "origin": "game"}
                for n, a in (("FUN_00100000", 0x100000), ("FUN_00100008", 0x100008),
                             ("FUN_00100010", 0x100010))]}), encoding="utf-8")
            groups = twins.catalog(asm, census)
            self.assertEqual(len(groups), 1)
            self.assertEqual([m["name"] for m in groups[0]["members"]],
                             ["FUN_00100000", "FUN_00100008"])
            self.assertEqual(groups[0]["members"][0]["symbols"], ["FUN_00101000"])

    def test_substitution_uses_longest_symbol_and_is_mechanical(self):
        self.assertEqual(propagate.substitute("FUN_00100000() FUN_00100000_tail",
                                               {"FUN_00100000": "FUN_00200000"}),
                         "FUN_00200000() FUN_00100000_tail")

    def test_symbol_mapping_rejects_non_injective_swap(self):
        src = {"name": "FUN_00100000", "symbols": ["FUN_00101000", "FUN_00101000"]}
        dest = {"name": "FUN_00200000", "symbols": ["FUN_00201000", "FUN_00202000"]}
        with self.assertRaisesRegex(ValueError, "inconsistente"):
            propagate.symbol_mapping(src, dest)


if __name__ == "__main__":
    unittest.main()
