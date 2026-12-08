"""Preenchimento de fim de seção deixado por `.p2align 3` nos objetos C."""
from __future__ import annotations

import struct
import tempfile
import unittest
from pathlib import Path

from decomp.tools import relocatable_c as rc, tool_paths

START, END = 0x00100000, 0x00100014  # 0x14 bytes: fim ≡ 4 (mod 8)
NAME = "FUN_00100000"
SECTION = f".text.code_{START:08x}"
CODE = struct.pack("<5I", 0x24020000, 0, 0x24420001, 0x03E00008, 0)  # nop interno de alinhamento em +4
COMPILERS = tool_paths.compilers_dir()


def make_object(text: bytes, align: int = 8, reloc_offset: int | None = None) -> bytes:
    """ELF32 relocável mínimo: seção de código, símbolo de função de 0x14 bytes e, opcional, um REL."""
    names = ["", SECTION, ".symtab", ".strtab", ".shstrtab", ".rel" + SECTION]
    shstr = b"\0".join(n.encode() for n in names) + b"\0"
    name_at = [shstr.index(n.encode() + b"\0") if n else 0 for n in names]
    strtab = b"\0" + NAME.encode() + b"\0"
    symtab = bytes(16) + struct.pack("<IIIBBH", 1, 0, END - START, 0x12, 0, 1)
    rel = b"" if reloc_offset is None else struct.pack("<II", reloc_offset, 4)
    blobs = [b"", text, symtab, strtab, shstr, rel]
    #        type, flags, link, info, align, entsize
    meta = [(0, 0, 0, 0, 0, 0), (1, 6, 0, 0, align, 0), (2, 0, 3, 1, 4, 16), (3, 0, 0, 0, 1, 0),
            (3, 0, 0, 0, 1, 0), (9, 0, 2, 1, 4, 8)]
    body, headers = bytearray(), b""
    for name, blob, (kind, flags, link, info, al, ent) in zip(name_at, blobs, meta):
        headers += struct.pack("<10I", name, kind, flags, 0, 52 + len(body), len(blob), link, info, al, ent)
        body += blob
    ehdr = bytearray(52)
    ehdr[:6] = b"\x7fELF\x01\x01"
    struct.pack_into("<I", ehdr, 32, 52 + len(body))
    struct.pack_into("<HHH", ehdr, 46, 40, len(names), 4)
    return bytes(ehdr) + bytes(body) + headers


class SectionPaddingTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.o = Path(tmp.name) / "f.o"

    def section(self):
        return next(s for s in rc.probe.elf_sections(self.o.read_bytes()) if s["name"] == SECTION)

    def test_check_object_refuses_section_larger_than_function(self):
        self.o.write_bytes(make_object(CODE + bytes(4)))
        err = rc.check_object(NAME, self.o, START, END)
        self.assertIn("0x18 bytes", err)
        self.assertIn("esperado 0x14", err)

    def test_check_object_refuses_alignment_above_4(self):
        self.o.write_bytes(make_object(CODE))
        self.assertIn("alinhamento 8", rc.check_object(NAME, self.o, START, END))

    def test_trim_removes_only_the_end_padding(self):
        self.o.write_bytes(make_object(CODE + bytes(4)))
        rc.trim_code_section(self.o, START, END)
        self.assertEqual((self.section()["size"], self.section()["align"]), (0x14, 4))
        self.assertEqual(rc.probe.object_function(self.o, NAME)[0], CODE)
        self.assertIsNone(rc.check_object(NAME, self.o, START, END))

    def test_trim_keeps_anything_that_is_not_padding(self):
        cases = {"código": make_object(CODE + struct.pack("<I", 0x24020001)),
                 "relocação": make_object(CODE + bytes(4), reloc_offset=0x14),
                 "maior que o alinhamento": make_object(CODE + bytes(8))}
        for label, data in cases.items():
            with self.subTest(label):
                self.o.write_bytes(data)
                rc.trim_code_section(self.o, START, END)
                self.assertEqual(self.o.read_bytes(), data)
                self.assertIsNotNone(rc.check_object(NAME, self.o, START, END))


class RealAssemblerTests(unittest.TestCase):
    def test_p2align_function_ending_on_4_mod_8(self):
        found = rc.probe.candidates(COMPILERS, ["sn-2.95.3-136"]) if COMPILERS.is_dir() else []
        compiler = next((c for c in found if c["id"] == rc.probe.PINNED_COMPILER), None)
        if compiler is None:
            self.skipTest("toolchain SN fixado não instalado")
        asm = (f'\t.section {SECTION}, "ax",@progbits\n\t.set noreorder\n\t.globl {NAME}\n\t.ent {NAME}\n'
               f"{NAME}:\n\taddiu $2,$0,0\n\t.p2align 3\n\taddiu $2,$2,1\n\tjr $31\n\tnop\n\t.end {NAME}\n")
        with tempfile.TemporaryDirectory() as tmp:
            s, o = Path(tmp) / "f.s", Path(tmp) / "f.o"
            s.write_text(asm, encoding="utf-8")
            ok, err = rc.probe.sn_assemble(compiler["assembler"], s, o)
            self.assertTrue(ok, err)
            rc.trim_code_section(o, START, END)
            self.assertIsNone(rc.check_object(NAME, o, START, END))
            self.assertEqual(rc.probe.object_function(o, NAME)[0], CODE)  # o nop interno continua lá


if __name__ == "__main__":
    unittest.main()
