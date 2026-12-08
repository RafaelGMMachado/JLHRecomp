"""Nops antes de div.s/sqrt.s/rsqrt.s no começo de um bloco (probe_compile.pad_fdiv_block_start)."""
from __future__ import annotations

import re
import unittest
from pathlib import Path

from decomp.tools import probe_compile as probe

ROOT = Path(__file__).resolve().parents[1]
ASM = ROOT / "decomp/asm/cod/000000.s"
DIV = "\tdiv.s\t$f1,$f20,$f0\n"
NOP = "\tnop\n"


def pad(text: str) -> str:
    return probe.pad_fdiv_block_start(text)


class PadFdivTests(unittest.TestCase):
    def test_first_in_block_after_label_gets_two_nops(self):
        for insn in (DIV, "\tsqrt.s\t$f0,$f12\n", "\trsqrt.s\t$f0,$f1,$f2\n"):
            self.assertEqual(pad("$L17:\n" + insn), "$L17:\n" + NOP * 2 + insn)

    def test_one_instruction_before_gets_one_nop(self):
        head = "$L2:\n\tl.s\t$f0,4($17)\n"
        self.assertEqual(pad(head + DIV), head + NOP + DIV)

    def test_two_words_before_need_nothing(self):
        for body in ("\tl.s\t$f2,88($sp)\n\tmov.s\t$f1,$f0\n", "\tli.s\t$f0,6.0e1\n", "\tmtc1\t$2,$f0\n",
                     "\tjal\tFUN_00001000\n", "\tl.s\t$f0,D_00100000\n"):
            text = "$L2:\n" + body + DIV
            self.assertEqual(pad(text), text)

    def test_conditional_branch_fall_through(self):
        reorder = "\tbc1f\t$L3\n"
        self.assertEqual(pad(reorder + DIV), reorder + NOP * 2 + DIV)
        filled = "\t.set\tnoreorder\n\tbc1tl\t$L3\n\taddu\t$2,$2,1\n\t.set\treorder\n"
        self.assertEqual(pad(filled + DIV), filled + NOP * 2 + DIV)

    def test_call_function_entry_and_delay_slot_are_not_block_starts(self):
        for text in ("\tjal\tFUN_00001000\n" + DIV, "FUN_00001000:\n" + DIV,
                     "\t.set\tnoreorder\n\tbeq\t$2,$0,$L3\n" + DIV + "\t.set\treorder\n",
                     "$L1:\n\tbreak\t7\n\tmul.s\t$f0,$f0,$f1\n" + DIV, "$L1:\n\tdiv\t$2,$3\n\tmflo\t$2\n" + DIV):
            self.assertEqual(pad(text), text)

    def test_nops_count_for_the_short_loop_rule(self):
        out = probe.pad_short_loops("$L4:\n" + DIV + "\tbne\t$2,$0,$L4\n")
        self.assertEqual(out.count("\tnop\n"), 2 + 1)  # 2 do div.s + 1 para o laço chegar a 6


@unittest.skipUnless(ASM.is_file(), "asm não gerado (python tools/setup.py)")
class OriginalAssemblyTests(unittest.TestCase):
    def test_no_fdiv_in_the_first_two_instructions_of_a_block(self):
        """A regra emulada vale em todo o executável original."""
        instruction = re.compile(r"/\* [0-9A-F]+ ([0-9A-F]{8}) ([0-9A-F]{8}) \*/\s+(\S+)")
        label = re.compile(r"\s*(\.L[0-9A-F]+:|jlabel )")
        found, bad = 0, []
        since_label = since_branch = None  # instruções desde o último rótulo / delay slot
        for line in ASM.read_text(encoding="utf-8").splitlines():
            if line.startswith("nonmatching "):
                since_label = since_branch = None
            elif label.match(line):
                since_label = 0
            elif m := instruction.search(line):
                word = int.from_bytes(bytes.fromhex(m.group(2)), "little")
                if word >> 21 == 0x230 and word & 0x3F in (3, 4, 0x16):
                    found += 1
                    if any(n is not None and 0 <= n < probe.FDIV_MIN_POSITION for n in (since_label, since_branch)):
                        bad.append(m.group(1))
                since_label = None if since_label is None else since_label + 1
                since_branch = None if since_branch is None else since_branch + 1
                if m.group(3).startswith("b") and m.group(3) != "break":
                    since_branch = -1
        self.assertGreater(found, 1000)
        self.assertEqual(bad, [])


if __name__ == "__main__":
    unittest.main()
