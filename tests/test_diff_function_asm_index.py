"""O índice em memória do assembly devolve o bloco certo e percebe quando o arquivo muda."""
from __future__ import annotations

import tempfile
import unittest
from pathlib import Path

from decomp.tools import diff_function as df


def block(name: str, vram: int, text: str) -> str:
    return f"nonmatching {name}, 0x4\n\nglabel {name}\n    /* 1000 {vram:08X} 01000000 */  {text}\nendlabel {name}\n\n"


class AsmIndexTests(unittest.TestCase):
    def test_blocks_are_separated_and_reloaded_on_change(self):
        with tempfile.TemporaryDirectory() as tmp:
            asm = Path(tmp) / "a.s"
            asm.write_text(block("f", 0x100000, "jal g") + block("f_2", 0x100004, "nop"), encoding="utf-8")
            self.assertEqual(df.asm_words(asm, "f"), [1])
            self.assertEqual(df.asm_reloc_symbols(asm, "f"), {0: "g"})
            self.assertEqual(df.asm_reloc_symbols(asm, "f_2"), {})
            with self.assertRaises(SystemExit):
                df.asm_words(asm, "g")
            asm.write_text(block("g", 0x100000, "jal outra_funcao"), encoding="utf-8")
            self.assertEqual(df.asm_reloc_symbols(asm, "g"), {0: "outra_funcao"})


if __name__ == "__main__":
    unittest.main()
