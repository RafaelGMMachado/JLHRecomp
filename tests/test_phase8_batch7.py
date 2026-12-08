"""Fase 8, lote 2/3 de 0x00278430..0x002a1760 (até 0x40 bytes): raízes casadas à mão, propagação, pulos e mapa de codegen.

Os testes que compilam usam a toolchain fixada e comparam com o asm do splat (não leem o ELF de
referência); são pulados se a toolchain não estiver instalada.
"""
from __future__ import annotations

import re
import unittest

from tests.test_phase7 import COMPILERS, ROOT, compiled_matches_asm
from tests.test_phase8 import listed, propagated, skipped

BATCH = "20261206-154452-002-fase8-00278430"
HAND = (
    "FUN_002784a0", "FUN_00278558", "FUN_00278620", "FUN_00278700", "FUN_00278848",
    "FUN_00278948", "FUN_00278a38", "FUN_00278b00", "FUN_00278c08", "FUN_00278cc8",
    "FUN_00278dd8", "FUN_00278ed0", "FUN_00278fa0", "FUN_00279030", "FUN_00279040",
    "FUN_00279050", "FUN_00279060", "FUN_00279070", "FUN_00279080", "FUN_00279090",
    "FUN_002790a0", "FUN_0027d468", "FUN_0027e140", "FUN_0027e190", "FUN_0027e1d0",
    "FUN_0027e8e8", "FUN_0027f120", "FUN_0027f860", "FUN_00280e68", "FUN_00280f38",
    "FUN_00281a70", "FUN_00281e58", "FUN_00282ff0", "FUN_00283030", "FUN_002836a0",
    "FUN_002836e0", "FUN_00283ee0", "FUN_00285900", "FUN_00285940", "FUN_00285be8",
    "FUN_00286070", "FUN_00287588", "FUN_002885e0", "FUN_00288b78", "FUN_00288bb8",
    "FUN_00289150", "FUN_00289190", "FUN_002894b0", "FUN_0028a0e0", "FUN_0028a120",
    "FUN_0028a8e0", "FUN_0028a920", "FUN_0028b140", "FUN_0028d5d8", "FUN_00292548",
    "FUN_00294640", "FUN_00294680", "FUN_00294700", "FUN_00296300", "FUN_00296c18",
    "FUN_00296c28", "FUN_00296c68", "FUN_0029d0b0", "FUN_0029d100", "FUN_0029eac8",
    "FUN_002a16d8", "FUN_002a1710", "FUN_002a1738", "func_00278430", "func_00278450",
    "func_00278468", "func_00278528", "func_002785C8", "func_002786A8", "func_002786C8",
    "func_002786F0", "func_00278770", "func_00278788", "func_002787A0", "func_002787B0",
    "func_002787C8", "func_002787E0", "func_002787F8", "func_00278810", "func_00278828",
    "func_002788D0", "func_002788E8", "func_002788F8", "func_00278930", "func_00278940",
    "func_002789F8", "func_00278A28", "func_00278AB8", "func_00278AC8", "func_00278B98",
    "func_00278BA8", "func_00278BB8", "func_00278BC8", "func_00278BD8", "func_00278BE8",
    "func_00278BF8", "func_00278C70", "func_00278DA8", "func_00278DC0", "func_00278E48",
    "func_00278E80", "func_00278E98", "func_00278F88", "func_00290898", "func_00293740",
)
PROPAGATED = {
    "func_0038D1E0": "func_00278528",
    "func_0038D1F0": "func_00278528",
    "func_0038D200": "func_00278528",
    "func_0038D210": "func_00278528",
    "func_0038D220": "func_00278528",
    "func_0038D230": "func_00278528",
    "func_0038D240": "func_00278528",
    "func_0038D250": "func_00278528",
    "func_00393BC8": "func_00278528",
    "func_00393BD8": "func_00278528",
    "func_00393BE8": "func_00278528",
    "func_00393BF8": "func_00278528",
    "func_00393C08": "func_00278528",
    "func_00393C18": "func_00278528",
    "func_00393C28": "func_00278528",
    "func_00393C38": "func_00278528",
    "func_003943C0": "func_002786A8",
    "func_003945E8": "func_00278528",
    "func_00394600": "func_00278528",
    "func_00394610": "func_00278528",
    "func_00394628": "func_00278528",
    "func_00394A38": "func_00278528",
    "func_00394A58": "func_00278528",
    "func_00399128": "func_00278528",
    "func_00399138": "func_00278528",
    "func_00399148": "func_00278528",
    "func_00399158": "func_00278528",
    "func_00399170": "func_00278528",
    "func_00399180": "func_00278528",
    "func_00399190": "func_00278528",
    "func_00399318": "func_00278528",
    "func_0039A4D8": "func_00278450",
    "func_0039A688": "func_00278528",
    "func_0039A698": "func_00278528",
    "func_0039A6A8": "func_00278528",
    "func_0039A6B8": "func_00278528",
    "func_0039A6C8": "func_00278528",
    "func_0039A6E8": "func_00278528",
    "func_0039A6F8": "func_00278528",
    "func_0039A708": "func_00278528",
    "func_0039A718": "func_00278528",
    "func_0039A730": "func_00278528",
    "func_0039A740": "func_00278528",
    "func_0039B080": "func_00278528",
    "func_0039B090": "func_00278528",
    "func_0039B0A0": "func_00278528",
    "func_0039B0B8": "func_00278528",
    "func_0039B0F0": "func_00278528",
    "func_0039B100": "func_00278528",
    "func_0039B110": "func_00278528",
    "func_0039B120": "func_00278528",
    "func_0039B130": "func_00278528",
    "func_0039B140": "func_00278528",
    "func_0039B150": "func_00278528",
}
SKIPPED = ("FUN_002a0df0", "FUN_002a0ee8", "FUN_002a0f28", "FUN_002a1390")
NEW_MAP_IDS = ("small-array-address", "negative-slti")


class Tables(unittest.TestCase):
    def test_roots_listed_and_not_propagated(self):
        rows, prop = listed(), propagated()
        for name in HAND:
            with self.subTest(name=name):
                self.assertIn(name, rows)
                self.assertNotIn(name, prop)
        for name, origin in PROPAGATED.items():
            with self.subTest(name=name):
                self.assertIn(name, rows)
                self.assertEqual(prop.get(name), origin)

    def test_skipped_have_reason_and_no_c(self):
        rows, skip = listed(), skipped()
        for name in SKIPPED:
            with self.subTest(name=name):
                self.assertEqual(skip[name][0], BATCH)
                self.assertGreater(len(skip[name][1]), 20)
                self.assertNotIn(name, rows)

    def test_fraction_in_c(self):
        candidates = [n for n in HAND if 0x00278430 <= int(listed()[n][1], 0) < 0x002A1760]
        total = len(candidates) + len(SKIPPED)
        self.assertGreaterEqual(len(candidates) / total, 0.6)

    def test_c_sources_have_no_instruction_asm(self):
        for name in HAND:
            text = (ROOT / "decomp/src" / f"{name}.c").read_text(encoding="utf-8")
            for stmt in re.findall(r"\basm\s*\(\s*\"([^\"]*)\"", text):
                self.assertRegex(stmt, r"^\.(extern|set)\b", name)
            self.assertNotIn("__asm__", text, name)

    def test_progress_line_and_map_entries(self):
        self.assertIn(BATCH, (ROOT / "docs/PHASE_PLAN.md").read_text(encoding="utf-8"))
        ids = [l.split("\t")[0] for l in (ROOT / "decomp/toolchain/codegen/map.tsv").read_text(encoding="utf-8").splitlines()
               if l.strip() and not l.startswith("#")]
        doc = (ROOT / "docs/CODEGEN_MAP.md").read_text(encoding="utf-8")
        for id_ in NEW_MAP_IDS:
            self.assertIn(id_, ids)
            self.assertIn(f"`{id_}`", doc)


@unittest.skipUnless(COMPILERS.is_dir(), "toolchain fixada ausente")
class Compile(unittest.TestCase):
    def test_roots_and_twins_match(self):
        rows = listed()
        for name in (*HAND, *PROPAGATED):
            with self.subTest(name=name):
                _n, start, end, src = rows[name]
                self.assertTrue(compiled_matches_asm(ROOT / "decomp/src" / src, name, int(start, 0), int(end, 0)))

    def test_new_map_contrasts_differ(self):
        rows = listed()
        for id_, name in (("small-array-address", "func_00278528"), ("negative-slti", "FUN_00296c18")):
            with self.subTest(id=id_):
                _n, start, end, _src = rows[name]
                base = ROOT / "decomp/toolchain/codegen" / id_
                self.assertTrue(compiled_matches_asm(base / "match.c", name, int(start, 0), int(end, 0)))
                self.assertFalse(compiled_matches_asm(base / "contrast.c", name, int(start, 0), int(end, 0)))


if __name__ == "__main__":
    unittest.main()
