"""Tables of batch 20261207-035030-001-fase8-001311a0 (no ELF or compiler needed)."""
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BATCH = "20261207-035030-001-fase8-001311a0"
MATCHED = """001321f0 00132970 00133a18 00134f08 00135e88 001366d0 00136728 00136a18 00136a78 00136ae8
00136ef8 00137430 001396d0 00139730 00139a78 00139ac8 0013a0b8 0013a110 0013a220 0013d898 0013f0a0
0013f6d0 0013F800 0013f9e0 00140ff0 00141158 001421f0 00142318 00142388 00142db0 00142f98 00143508""".split()
SKIPPED = ["FUN_00135190", "FUN_00135728", "FUN_00141fc8"]


def name_of(address):
    return ("func_" if address == "0013F800" else "FUN_") + address


def rows(path):
    return [line.split("\t") for line in (ROOT / path).read_text(encoding="utf-8-sig").splitlines()
            if line.strip() and not line.startswith("#")]


class BatchTables(unittest.TestCase):
    def test_matched_are_listed_once_with_pure_c(self):
        listed = rows("decomp/src/functions.tsv")
        for name in map(name_of, MATCHED):
            with self.subTest(name=name):
                found = [r for r in listed if r[0] == name]
                self.assertEqual(len(found), 1)
                self.assertEqual(int(found[0][1], 16), int(name.split("_")[1], 16))
                self.assertLessEqual(int(found[0][2], 16) - int(found[0][1], 16), 0x80)
                source = (ROOT / "decomp/src" / found[0][3]).read_text(encoding="utf-8")
                self.assertIsNone(re.search(r"__asm__|\.word|\.incbin|\basm\s*\(", source))

    def test_skipped_have_reason_near_source_and_no_c(self):
        skipped = {r[0]: r[1:] for r in rows("docs/matching/skipped.tsv")}
        listed = {r[0] for r in rows("decomp/src/functions.tsv")}
        for name in SKIPPED:
            with self.subTest(name=name):
                if name not in skipped:  # casada depois (repescagem/permuter): tem que estar em C
                    self.assertIn(name, listed)
                    continue
                self.assertEqual(skipped[name][0], BATCH)
                self.assertTrue(skipped[name][1].strip())
                self.assertNotIn(name, listed)
                near = (ROOT / "docs/matching/near" / f"{name}.c").read_text(encoding="utf-8")
                self.assertNotIn("#include", near)


if __name__ == "__main__":
    unittest.main()
