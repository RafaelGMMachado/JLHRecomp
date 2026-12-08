from __future__ import annotations

import tempfile
import unittest
from pathlib import Path

from decomp.tools.relocatable_link import linker_script, sectionize_text


class DeadCodeGapSectionTests(unittest.TestCase):
    """`.align` before dead code between functions becomes an aligned gap section."""

    SOURCE = (
        ".align 3\n"
        "nonmatching FUN_00100000, 0xC\n"
        "glabel FUN_00100000\n"
        "    /* 0 00100000 0800E003 */  jr $ra\n"
        "    /* 4 00100004 00000000 */   nop\n"
        "    /* 8 00100008 00000000 */  nop\n"
        "endlabel FUN_00100000\n"
        "    /* C 0010000C 00000000 */  nop\n"
        "\n"
        ".align 3\n"
        "\n"
        "    /* 10 00100010 1000BD27 */  addiu $sp, $sp, 0x10\n"
        "    /* 14 00100014 00000000 */  nop\n"
        "\n"
        ".align 3\n"
        "nonmatching FUN_00100018, 0x8\n"
        "glabel FUN_00100018\n"
        "    /* 18 00100018 0800E003 */  jr $ra\n"
        "    /* 1C 0010001C 00000000 */   nop\n"
        "endlabel FUN_00100018\n"
    )

    def sectionize(self, source: str) -> str:
        with tempfile.TemporaryDirectory() as temp:
            src, out = Path(temp) / "in.s", Path(temp) / "out.s"
            src.write_text(source, encoding="utf-8")
            sectionize_text(src, out)
            return out.read_text(encoding="utf-8")

    def test_dead_code_after_padding_gets_own_aligned_section(self):
        text = self.sectionize(self.SOURCE)
        self.assertIn('.section .text.unassigned_0010000c, "ax",@progbits', text)
        self.assertIn('.section .text.unassigned_00100010, "ax",@progbits\n'
                      "# RELOC_ALIGN .text.unassigned_00100010 3", text)
        self.assertIn("# RELOC_ALIGN .text.code_00100018 3", text)
        # No in-section .align is left in any gap.
        gap = text.split(".text.unassigned_0010000c", 1)[1].split(".text.code_00100018", 1)[0]
        self.assertNotIn(".align", gap)

    def test_dead_code_in_word_form_gets_own_aligned_section(self):
        text = self.sectionize(self.SOURCE.replace(
            "    /* 10 00100010 1000BD27 */  addiu $sp, $sp, 0x10\n",
            "    .word 0x27BD0010  # 10 00100010 1000BD27 addiu $sp, $sp, 0x10\n",
        ).replace(
            "    /* 14 00100014 00000000 */  nop\n",
            "    .word 0x00000000  # 14 00100014 00000000 nop\n",
        ))
        self.assertIn('.section .text.unassigned_00100010, "ax",@progbits\n'
                      "# RELOC_ALIGN .text.unassigned_00100010 3", text)
        gap = text.split(".text.unassigned_0010000c", 1)[1].split(".text.code_00100018", 1)[0]
        self.assertNotIn(".align", gap)

    def test_align_before_function_still_attaches_to_function(self):
        text = self.sectionize(self.SOURCE.replace(
            "    /* 10 00100010 1000BD27 */  addiu $sp, $sp, 0x10\n"
            "    /* 14 00100014 00000000 */  nop\n\n.align 3\n", ""
        ).replace("FUN_00100018, 0x8", "FUN_00100010, 0x8").replace("/* 18 00100018", "/* 10 00100010")
         .replace("/* 1C 0010001C", "/* 14 00100014"))
        self.assertIn("# RELOC_ALIGN .text.code_00100010 3", text)
        self.assertNotIn("RELOC_ALIGN .text.unassigned", text)


class CFunctionSectionTests(unittest.TestCase):
    def test_c_candidate_uses_ordered_c_object_section(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            text = root / "text.s"
            data = root / "data.s"
            output = root / "link.ld"
            text.write_text(
                '.section .text.code_00112eb0, "ax",@progbits\n'
                '# C_OBJECT .text.code_00112eb0 build/asm/c/FUN_00112eb0.o\n'
                '.section .text.unassigned_00112ed8, "ax",@progbits\n',
                encoding="utf-8",
            )
            data.write_text('.section .data.d_003a4d00, "aw",@progbits\n', encoding="utf-8")

            linker_script(None, output, text, data)

            linked = output.read_text(encoding="utf-8")
            self.assertIn("build/asm/c/FUN_00112eb0.o(.text.code_00112eb0);", linked)
            self.assertNotIn("build/asm/cod/000000.o(.text.code_00112eb0);", linked)


if __name__ == "__main__":
    unittest.main()
