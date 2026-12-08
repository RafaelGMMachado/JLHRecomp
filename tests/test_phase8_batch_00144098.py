"""Tabelas do lote 20261207-035030-002-fase8-00144098 (não lê o ELF de referência)."""
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MATCHED = """00144098 00145c58 00146038 00147710 00148358 001486b0 00148708 00148d78 00148fa0
00149b08 0014a180 0014dbd8 0014dc30 0014dcb0 0014dd30 0014f840 0014fe68 00154f60 00158368 0015d7b0
0015d7f8 0015daf0 0015dd08 0015e650 00160430 001628f8 00162bf8 00164e10 00165d68 001663d0 00166428
00166640""".split()
# Casavam no diff_function.py, mas saíram do build: a seção C alinhada em 8 quebra o SHA.
SKIPPED_LATER = ("FUN_001484b0", "FUN_00166820")


def table(path):
    lines = (ROOT / path).read_text(encoding="utf-8-sig").splitlines()
    return [line.split("\t") for line in lines if line and not line.startswith("#")]


class Batch00144098Tables(unittest.TestCase):
    def test_matched_are_listed_once_in_plain_c(self):
        names = [row[0] for row in table("decomp/src/functions.tsv")]
        for address in MATCHED:
            name = "FUN_" + address
            with self.subTest(name=name):
                self.assertEqual(names.count(name), 1)
                source = (ROOT / "decomp/src" / (name + ".c")).read_text(encoding="utf-8")
                for statement in re.findall(r'\basm\s*\(\s*"([^"]*)"', source):
                    self.assertRegex(statement, r"^\.(extern|set)\b")
                self.assertNotIn("__asm__", source)

    def test_matched_are_not_skipped(self):
        skipped = {row[0] for row in table("docs/matching/skipped.tsv")}
        self.assertFalse(skipped & {"FUN_" + address for address in MATCHED})

    def test_removed_from_build_are_skipped_not_listed(self):
        skipped = {row[0]: row for row in table("docs/matching/skipped.tsv")}
        names = {row[0] for row in table("decomp/src/functions.tsv")}
        for name in SKIPPED_LATER:
            with self.subTest(name=name):
                self.assertNotIn(name, names)
                self.assertEqual(skipped[name][3], "ferramenta")

    def test_new_codegen_entries_have_both_sources(self):
        rows = {row[0]: row for row in table("decomp/toolchain/codegen/map.tsv")}
        for entry in ("empty-do-barrier",):  # goto-loop-align: obsoleta com a flag fixada
            with self.subTest(entry=entry):
                match, contrast = (ROOT / rows[entry][4]), (ROOT / rows[entry][5])
                self.assertNotEqual(match.read_text(encoding="utf-8"), contrast.read_text(encoding="utf-8"))


if __name__ == "__main__":
    unittest.main()
