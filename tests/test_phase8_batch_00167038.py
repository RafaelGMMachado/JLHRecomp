"""Tabelas do lote 20261207-052637-001-fase8-00167038 (a igualdade binária é papel dos gates)."""
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BATCH = "20261207-052637-001-fase8-00167038"


def table(path):
    rows = {}
    for line in (ROOT / path).read_text(encoding="utf-8-sig").splitlines():
        if line and not line.startswith("#"):
            cols = line.split("\t")
            rows[cols[0]] = cols[1:]
    return rows


class BatchTables(unittest.TestCase):
    def test_skipped_have_reason_and_no_c(self):
        c_list = table("decomp/src/functions.tsv")
        mine = {n: v for n, v in table("docs/matching/skipped.tsv").items() if v[0] == BATCH}
        for name, (_batch, reason, *_categoria) in mine.items():
            with self.subTest(name=name):
                self.assertTrue(reason.strip())
                self.assertNotIn(name, c_list)
                if "salvo em near" in reason and name not in c_list:
                    self.assertTrue((ROOT / f"docs/matching/near/{name}.c").is_file())

    def test_listed_sources_exist(self):
        for name, cols in table("decomp/src/functions.tsv").items():
            if 0x00167038 <= int(cols[0], 0) < 0x00179788:
                with self.subTest(name=name):
                    self.assertTrue((ROOT / "decomp/src" / cols[2]).is_file())


if __name__ == "__main__":
    unittest.main()
