"""Fase 8, lote 3/3 de 0x001aa260..0x001e5df8 (até 0x40 bytes): raízes casadas à mão, propagação, pulos e mapa de codegen.

Os testes que compilam usam a toolchain fixada e comparam com o asm do splat (não leem o ELF de
referência); são pulados se a toolchain não estiver instalada.
"""
from __future__ import annotations

import re
import unittest

from tests.test_phase7 import COMPILERS, ROOT, compiled_matches_asm
from tests.test_phase8 import listed, propagated, skipped

BATCH = "20261206-015208-003-fase8-001aa260"
HAND = (
    "FUN_001aa260", "FUN_001aa2a0", "FUN_001aa2e0", "FUN_001ad668", "FUN_001b33e8",
    "FUN_001b3410", "FUN_001b3450", "FUN_001b3470", "FUN_001b3538", "FUN_001b36c0",
    "func_001B3AF0", "FUN_001b5600", "FUN_001b7d38", "FUN_001bb850", "FUN_001bde48",
    "FUN_001bde78", "FUN_001bdef8", "FUN_001be368", "FUN_001bf6d0", "FUN_001bf708",
    "FUN_001bf748", "FUN_001c0478", "FUN_001ca388", "FUN_001ca4e8", "FUN_001ca4f0",
    "FUN_001ca4f8", "func_001CC720", "func_001CC740", "func_001CC790", "FUN_001cce68",
    "FUN_001cce80", "FUN_001cd0f0", "FUN_001cd4b0", "func_001D2188", "FUN_001d2718",
    "FUN_001d2720", "FUN_001d3348", "func_001D5828", "FUN_001d6578", "func_001D6598",
    "FUN_001d6b00", "func_001D7C68", "FUN_001d87e8", "func_001D9200", "func_001D9650",
    "FUN_001d99f8", "func_001DA0B0", "func_001DA158", "FUN_001da160", "func_001DBC48",
    "func_001DC638", "FUN_001dc640", "func_001DD468", "FUN_001ddb58", "FUN_001e0228",
    "FUN_001e12e8", "FUN_001e1318", "FUN_001e1390", "func_001E2888", "func_001E31D0",
    "FUN_001e3638", "FUN_001e3648", "FUN_001e3670", "func_001E3690", "FUN_001e4b60",
    "FUN_001be728", "FUN_001d3128", "func_001DDB80", "FUN_001c0210", "FUN_001c02a8",
    "FUN_001df700", "func_001DDC28", "func_001E5D48",
)
PROPAGATED = {
    "FUN_002bf4f0": "FUN_001d2718",
    "FUN_002bf4e8": "FUN_001d2720",
}
SKIPPED = (
    "FUN_001aa628", "FUN_001aa6a8", "FUN_001aa720", "FUN_001aa800", "func_001ABCE8",
    "FUN_001abcf0", "func_001ABDF8", "func_001AEA68", "func_001B01B8", "func_001B3380",
    "func_001B3448", "func_001B34A0", "func_001B3528", "func_001B35B0", "func_001B36E0",
    "func_001B3CE8", "func_001B40A8", "func_001B4F68", "func_001B4FE8", "func_001B55F0",
    "func_001B74B8", "func_001BBDC8", "func_001BD8D8", "FUN_001be448", "func_001BF700",
    "func_001BF738", "FUN_001c0278", "func_001C0470", "FUN_001c0498", "FUN_001c04b8",
    "FUN_001c4eb8", "func_001CC760", "FUN_001ccca8", "FUN_001cce08", "FUN_001cce40",
    "FUN_001cd088", "FUN_001cd0c0", "FUN_001cd120", "func_001CD148", "FUN_001cd490",
    "FUN_001cdf00", "func_001D3E00", "func_001DF6F8", "func_001E0220", "FUN_001e45f8",
    "FUN_001e4b28",
)
NEW_MAP_IDS = ("ptr-arith-index", "or-of-flags", "ne-and-return")  # temp-per-store: obsoleta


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
        # Fragmentos pulados neste lote e depois reclassificados como lacuna dead_code (tarefa de
        # fronteiras 20261206-161210) saem do skipped.tsv e do censo.
        dead = {int(l.split("\t")[0], 16) for l in (ROOT / "docs/census/dead_code.tsv").read_text(encoding="utf-8").splitlines()
                if l.strip() and not l.startswith("#")}
        for name in SKIPPED:
            with self.subTest(name=name):
                if name not in skip and int(name.split("_")[1], 16) in dead:
                    self.assertNotIn(name, rows)
                    continue
                if name not in skip:  # casada depois (repescagem/permuter): tem que estar em C
                    self.assertIn(name, rows)
                    continue
                self.assertEqual(skip[name][0], BATCH)
                self.assertGreater(len(skip[name][1]), 20)
                self.assertNotIn(name, rows)

    def test_fraction_in_c(self):
        total = len(HAND) + len(SKIPPED)
        self.assertGreaterEqual(len(HAND) / total, 0.6)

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
        for id_, name in (("ptr-arith-index", "FUN_001c02a8"), ("or-of-flags", "FUN_001b3538"),
                          ("ne-and-return", "func_001DDB80")):
            with self.subTest(id=id_):
                _n, start, end, _src = rows[name]
                base = ROOT / "decomp/toolchain/codegen" / id_
                self.assertTrue(compiled_matches_asm(base / "match.c", name, int(start, 0), int(end, 0)))
                self.assertFalse(compiled_matches_asm(base / "contrast.c", name, int(start, 0), int(end, 0)))


if __name__ == "__main__":
    unittest.main()
