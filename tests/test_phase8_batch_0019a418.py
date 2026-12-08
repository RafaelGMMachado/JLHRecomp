"""Tabelas do lote 20261207-075746-002-fase8-0019a418 (não lê o ELF de referência)."""
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BATCH = "20261207-075746-002-fase8-0019a418"
MATCHED = """FUN_0019a418 FUN_0019b818 FUN_0019bdc0 FUN_0019c1f0 FUN_0019c268 FUN_0019c6e0 FUN_0019c760
func_0019CA30 FUN_0019ce60 FUN_0019d028 FUN_0019d250 FUN_0019d6d8 FUN_0019d7c8 FUN_0019dca8 FUN_0019dde0
FUN_0019e0d0 FUN_0019f3d0 FUN_001a0c90 FUN_001a12b0 FUN_001a1590 FUN_001a5a38 FUN_001a5a88 FUN_001a5ad0
FUN_001a5b60 FUN_001a5ed0 FUN_001a5fb0 FUN_001a7930 FUN_001a8458 FUN_001a9220 FUN_001abf10""".split()


def table(path):
    lines = (ROOT / path).read_text(encoding="utf-8-sig").splitlines()
    return [line.split("\t") for line in lines if line and not line.startswith("#")]


class Batch0019a418Tables(unittest.TestCase):
    def test_matched_are_listed_once_in_plain_c(self):
        # Só presença: o permuter automático pode acrescentar funções deste lote depois.
        names = [row[0] for row in table("decomp/src/functions.tsv")]
        for name in MATCHED:
            with self.subTest(name=name):
                self.assertEqual(names.count(name), 1)
                source = (ROOT / "decomp/src" / (name + ".c")).read_text(encoding="utf-8")
                for statement in re.findall(r'\basm\s*\(\s*"([^"]*)"', source):
                    self.assertRegex(statement, r"^\.(extern|set)\b")
                self.assertNotIn("__asm__", source)
                self.assertNotIn("#include", source)

    def test_skipped_rows_have_reason(self):
        rows = [row for row in table("docs/matching/skipped.tsv") if row[1] == BATCH]
        self.assertFalse({row[0] for row in rows} & set(MATCHED))
        for row in rows:
            with self.subTest(name=row[0]):
                self.assertTrue(row[2].strip())


if __name__ == "__main__":
    unittest.main()
