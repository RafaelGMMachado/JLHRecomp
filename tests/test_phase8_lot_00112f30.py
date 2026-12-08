"""Tables of lot 20261207-031139-002-fase8-00112f30 (0x00112f30..0x001311a0)."""
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
LOT = "20261207-031139-002-fase8-00112f30"

# Candidates that were skipped; a later pass may move any of them to C.
PENDING = """FUN_00113170 FUN_00116e50 FUN_0011a368 FUN_0011af50 FUN_0011b2e0
FUN_0011ef70 FUN_0011efc8 FUN_00122cf0 FUN_0012b760 FUN_0012e0f0""".split()

MATCHED = """FUN_00112f30 FUN_00115220 FUN_001152a8 FUN_001182d0 FUN_001183a0
FUN_001191c8 FUN_001198b0 FUN_001199a0 FUN_0011a1c8 FUN_0011a250 FUN_0011a2e0
FUN_0011b258 FUN_0011b358 FUN_0011b3b8 FUN_0011b608 FUN_0011c1f8 FUN_0011c908
func_0011DAB0 FUN_0011dfb8 FUN_00121f28 FUN_00122620 FUN_00122e00 FUN_00122e68
FUN_00122fd0 FUN_00123238 FUN_001240b0 FUN_00125550 FUN_00127500 FUN_001297b8
FUN_0012a510 FUN_0012b090 FUN_0012bcc0 FUN_0012c188 FUN_0012caa8 FUN_0012d2d8
FUN_0012d328 FUN_0012d640 FUN_0012d9f8 FUN_0012e150 FUN_0012e290 FUN_0012e680
FUN_0012ec60 FUN_0012f1c8 FUN_0012f910 FUN_001308f8 FUN_00131158""".split()


def table(path):
    lines = (ROOT / path).read_text(encoding="utf-8-sig").splitlines()
    return {c[0]: c[1:] for c in (l.split("\t") for l in lines if l and not l.startswith("#"))}


class LotTables(unittest.TestCase):
    def test_matched_are_listed_and_are_plain_c(self):
        listed = table("decomp/src/functions.tsv")
        self.assertEqual(len(MATCHED), 46)
        for name in MATCHED:
            with self.subTest(name=name):
                self.assertIn(name, listed)
                text = (ROOT / "decomp/src" / listed[name][2]).read_text(encoding="utf-8")
                for body in re.findall(r"\basm\s*\(\s*\"([^\"]*)\"", text):
                    self.assertRegex(body, r"^\.(extern|set)\b")

    def test_pending_are_in_c_or_skipped_with_reason(self):
        listed = table("decomp/src/functions.tsv")
        skipped = table("docs/matching/skipped.tsv")
        for name in PENDING:
            with self.subTest(name=name):
                if name in listed:
                    self.assertNotIn(name, skipped)
                else:
                    batch = skipped[name][0]  # uma repescagem posterior pode assumir a linha
                    self.assertTrue(batch == LOT or (batch.endswith("-fase8-repescagem") and batch > LOT), batch)
                    self.assertTrue(skipped[name][1].strip())


if __name__ == "__main__":
    unittest.main()
