"""Tabelas do lote 20261207-052637-002-fase8-00179788 (não lê o ELF de referência)."""
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BATCH = "20261207-052637-002-fase8-00179788"
MATCHED = """FUN_00179858 FUN_001798c0 FUN_00179cd0 FUN_00179d48 FUN_00179dc0 FUN_0017a110 FUN_0017a158
FUN_0017a208 FUN_0017a760 FUN_0017bee8 FUN_0017cb00 FUN_0017d2d0 FUN_0017d480 FUN_0017d628
FUN_00181ce8 FUN_00181e88 FUN_00181ef8 FUN_00182110 FUN_00182690 FUN_001846f0 FUN_00186448 FUN_001864b8
FUN_001865c8 FUN_00186638 FUN_001866a8 FUN_001867b8 FUN_001881c0 FUN_00188e30 FUN_00188ea8 FUN_00188f00
FUN_00188f60 func_00181AC0""".split()


def table(path):
    lines = (ROOT / path).read_text(encoding="utf-8-sig").splitlines()
    return [line.split("\t") for line in lines if line and not line.startswith("#")]


class Batch00179788Tables(unittest.TestCase):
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

    def test_skipped_rows_have_reason(self):
        rows = [row for row in table("docs/matching/skipped.tsv") if row[1] == BATCH]
        self.assertFalse({row[0] for row in rows} & set(MATCHED))
        for row in rows:
            with self.subTest(name=row[0]):
                self.assertTrue(row[2].strip())

    def test_new_codegen_entries_have_both_sources(self):
        rows = {row[0]: row for row in table("decomp/toolchain/codegen/map.tsv")}
        for entry in ("result-if-else", "scalar-alias-reload"):
            with self.subTest(entry=entry):
                match, contrast = ROOT / rows[entry][4], ROOT / rows[entry][5]
                self.assertNotEqual(match.read_text(encoding="utf-8"), contrast.read_text(encoding="utf-8"))


if __name__ == "__main__":
    unittest.main()
