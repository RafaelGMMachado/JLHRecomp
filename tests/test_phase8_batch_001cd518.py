"""Tabelas do lote 20261207-144320-002-fase8-001cd518 (não lê o ELF de referência)."""
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BATCH = "20261207-144320-002-fase8-001cd518"
MATCHED = """FUN_001cd518 func_001D10E8 FUN_001d1d10 FUN_001d2270 FUN_001d2370 FUN_001d24c0 FUN_001d2728
FUN_001d54b0 FUN_001d6640 FUN_001d8b28 FUN_001d95e0 FUN_001ddad0 FUN_001df698 FUN_001e1338 FUN_001e3418
FUN_001e45b0 FUN_001e4628 FUN_001e6860 FUN_001e68d8 FUN_001ed798 FUN_001f0500 FUN_001f2970 FUN_001f32a0
FUN_001f3b70 FUN_001f4d80 FUN_001f5ea8 FUN_001f60e8 FUN_001f6260 FUN_001f62b0 FUN_001f6540 FUN_001f7550
FUN_001f8138 FUN_001fad90 FUN_001fce68 FUN_001fdb10 FUN_001ff680 FUN_001ffa80 FUN_001ffaf0 FUN_00203138
FUN_00203268 FUN_00203340 FUN_00203438 FUN_00203528 FUN_00203598 FUN_00203860""".split()


def table(path):
    lines = (ROOT / path).read_text(encoding="utf-8-sig").splitlines()
    return [line.split("\t") for line in lines if line and not line.startswith("#")]


class Batch001cd518Tables(unittest.TestCase):
    def test_matched_are_listed_once_in_plain_c(self):
        # Só presença: o permuter automático pode acrescentar funções deste lote depois.
        names = [row[0] for row in table("decomp/src/functions.tsv")]
        self.assertEqual(len(MATCHED), 45)
        for name in MATCHED:
            with self.subTest(name=name):
                self.assertEqual(names.count(name), 1)
                source = (ROOT / "decomp/src" / (name + ".c")).read_text(encoding="utf-8")
                for statement in re.findall(r'\basm\s*\(\s*"([^"]*)"', source):
                    self.assertRegex(statement, r"^\.(extern|set)\b")
                self.assertNotIn("__asm__", source)
                self.assertNotIn("#include", source)

    def test_polished_function_left_skipped_list(self):
        name = "FUN_001ee850"
        rows = [row for row in table("decomp/src/functions.tsv") if row[0] == name]
        self.assertEqual(rows, [[name, "0x001ee850", "0x001ee89c", name + ".c"]])
        self.assertNotIn(name, [row[0] for row in table("docs/matching/skipped.tsv")])
        source = (ROOT / "decomp/src" / (name + ".c")).read_text(encoding="utf-8")
        self.assertNotRegex(source, r"\basm\b|__asm__|#include")

    def test_skipped_rows_have_reason(self):
        rows = [row for row in table("docs/matching/skipped.tsv") if row[1] == BATCH]
        self.assertFalse({row[0] for row in rows} & set(MATCHED))
        for row in rows:
            with self.subTest(name=row[0]):
                self.assertTrue(row[2].strip())


if __name__ == "__main__":
    unittest.main()
