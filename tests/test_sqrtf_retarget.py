"""`sqrtf` no assembly do cc1 vira a sqrtf do jogo (FUN_0036e610) antes de montar."""
from __future__ import annotations

import unittest

from decomp.tools import probe_compile as probe

CC1 = """\t.text
\t.ent\tFUN_00001000
FUN_00001000:
\tsqrt.s\t$f0,$f12
\tc.eq.s\t$f0,$f0
\tbc1t\t$L2
\tjal\tsqrtf
$L2:
\tj\tsqrtf
\t.end\tFUN_00001000
"""


class RetargetSqrtfTests(unittest.TestCase):
    def test_jal_and_j_are_retargeted(self):
        out = probe.retarget_sqrtf(CC1)
        self.assertIn("\tjal\tFUN_0036e610\n", out)
        self.assertIn("\tj\tFUN_0036e610\n", out)
        self.assertNotIn("sqrtf", out)
        self.assertIn("\tsqrt.s\t$f0,$f12\n", out)

    def test_trailing_comment_is_kept(self):
        self.assertEqual(probe.retarget_sqrtf("\tjal\tsqrtf # x\n"), "\tjal\tFUN_0036e610 # x\n")

    def test_similar_names_and_other_uses_do_not_change(self):
        text = ("\tjal\tsqrtf2\n\tjal\t__ieee754_sqrtf\n\tjal\tsqrtf_r\n\tjal\tmy.sqrtf\n"
                "\tjal\tsqrtfl\n\tjal\tsqrt\n\tbeq\t$2,$0,sqrtf\n\tla\t$2,sqrtf\n\tlui\t$2,%hi(sqrtf)\n"
                '\t.ascii\t"jal sqrtf"\n')
        self.assertEqual(probe.retarget_sqrtf(text), text)

    def test_unit_that_defines_sqrtf_is_untouched(self):
        for definition in ("\t.ent\tsqrtf\n", "sqrtf:\n"):
            text = definition + "\tjal\tsqrtf\n"
            self.assertEqual(probe.retarget_sqrtf(text), text)

    def test_common_build_step_applies_it(self):
        self.assertIn("\tjal\tFUN_0036e610\n", probe.pad_short_loops(CC1))


if __name__ == "__main__":
    unittest.main()
