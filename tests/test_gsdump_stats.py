import contextlib
import io
import json
import struct
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tests"))
import gsdump  # noqa: E402
import gsdump_stats  # noqa: E402
from test_gsdump import build, transfer  # noqa: E402


def quad(low, high=0):
    return struct.pack("<QQ", low, high)


def tag(nloop, flag, regs, prim=None, eop=1):
    low = nloop | eop << 15 | flag << 58 | (len(regs) & 15) << 60
    if prim is not None:
        low |= 1 << 46 | prim << 47
    return quad(low, sum(r << (4 * i) for i, r in enumerate(regs)))


def ad(address, value):
    return quad(value, address)


def a_plus_d(*writes):
    return tag(len(writes), 0, [0xE]) + b"".join(ad(a, v) for a, v in writes)


# FRAME_1: FBP=0x70 (base block 0xE00), FBW=8, PSMCT32. TEX0_1: TBP0=0x2000, PSMT8, CLUT CT32.
FRAME = 0x70 | 8 << 16
TEX0 = 0x2000 | 0x13 << 20
ALPHA = 0 | 1 << 2 | 0 << 4 | 1 << 6  # (Cs-Cd)*As+Cd
TEST = 1 | 6 << 1 | 1 << 16 | 2 << 17  # alpha GREATER, Z GEQUAL
SPRITE = 6 | 1 << 4 | 1 << 6 | 1 << 8  # textured, blended, UV
SETUP = a_plus_d((0x4C, FRAME), (0x06, TEX0), (0x42, ALPHA), (0x47, TEST), (0x4E, 1 << 24 | 1 << 32))


def stats(*packets):
    return gsdump_stats.collect(gsdump.parse(build(b"".join(packets))))


class StatsTest(unittest.TestCase):
    def test_packed_with_prim_in_tag_and_adc(self):
        # Two sprites through PRE/PRIM; then a triangle strip whose ADC bit skips one triangle.
        sprites = tag(2, 0, [3, 5, 3, 5], prim=SPRITE) + bytes(16 * 8)
        strip = a_plus_d((0x00, 4)) + tag(5, 0, [5]) + b"".join(
            quad(0, (1 << (111 - 64)) if i == 3 else 0) for i in range(5))
        result = stats(transfer(3, SETUP + sprites + strip))
        self.assertEqual(result["primitivas"], {"sprite": 2, "triangle_strip": 2})
        self.assertEqual(result["vertices_sem_desenho"], 1)
        self.assertEqual(result["texturas"], {"PSMT8 CLUT PSMCT32 CSM1 MODULATE": 2})
        self.assertEqual(result["blend"], {"(Cs-Cd)*As+Cd": 2})
        self.assertEqual(result["testes"], {"alpha GREATER falha=KEEP": 4, "profundidade GEQUAL": 4})
        self.assertEqual(result["framebuffers"], {"base=0x0E00 largura=512 PSMCT32": 4})
        self.assertEqual(result["zbuffers"], {"PSMZ24 escrita=nao": 4})
        self.assertEqual(result["framebuffer_como_textura"], {})
        self.assertEqual(result["paths"]["PATH1"]["giftags"], {"PACKED": 4})

    def test_reglist_odd_count_is_padded(self):
        # PRIM, XYZ2, XYZ2 in 64-bit registers: two quadwords, the last half is padding.
        packet = tag(1, 1, [0, 5, 5]) + quad(6, 0) + quad(0, 0xDEAD)
        result = stats(transfer(2, packet + a_plus_d((0x45, 1))))
        self.assertEqual(result["primitivas"], {"sprite": 1})
        self.assertEqual(result["registradores"]["0x45"], 1)
        self.assertEqual(result["framebuffers"], {"desconhecido": 1})
        self.assertEqual(result["paths"]["PATH3"]["giftags"], {"PACKED": 1, "REGLIST": 1})

    def test_image_and_split_between_transfers(self):
        upload = a_plus_d((0x50, 0x14 << 56), (0x53, 0)) + tag(3, 2, [0]) + bytes(48)
        draw = SETUP + tag(1, 0, [5, 5], prim=SPRITE) + bytes(32)
        # PATH3 is cut inside a tag and inside the image; PATH1 is interleaved.
        result = stats(transfer(2, upload[:20]), transfer(3, draw), transfer(2, upload[20:70]),
                       transfer(2, upload[70:]))
        self.assertEqual(result["transferencias"], {"host_para_local PSMT4": 1})
        self.assertEqual(result["paths"]["PATH3"]["bytes"], len(upload))
        self.assertEqual(result["paths"]["PATH3"]["transfers"], 3)
        self.assertEqual(result["paths"]["PATH3"]["bytes_imagem"], 48)
        self.assertEqual(result["paths"]["PATH3"]["giftags"], {"IMAGE": 1, "PACKED": 1})
        self.assertFalse(result["paths"]["PATH3"]["incompleto"])
        self.assertEqual(result["primitivas"], {"sprite": 1})

    def test_incomplete_packet_is_reported(self):
        result = stats(transfer(1, tag(4, 2, [0]) + bytes(16)))
        self.assertTrue(result["paths"]["PATH2"]["incompleto"])

    def test_framebuffer_as_texture(self):
        sample = a_plus_d((0x4C, 0x10 | 8 << 16), (0x06, 0x0E00)) + tag(1, 0, [5, 5], prim=SPRITE) + bytes(32)
        draw = SETUP + tag(1, 0, [5, 5], prim=SPRITE) + bytes(32)
        result = stats(transfer(3, draw + sample))
        self.assertEqual(result["framebuffer_como_textura"], {"base=0x0E00": 1})

    def test_prmode_and_second_context(self):
        packet = a_plus_d((0x1A, 0), (0x1B, 1 << 6 | 1 << 9), (0x43, 0x80 << 32 | 2 << 4 | 1 << 6), (0x00, 6))
        result = stats(transfer(3, packet + tag(1, 0, [5, 5]) + bytes(32)))
        self.assertEqual(result["blend"], {"(Cs-Cs)*FIX(128)+Cd": 1})

    def test_command_line(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "a.gs"
            path.write_bytes(build(transfer(3, SETUP) + struct.pack("<BB", 1, 0)))
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                self.assertEqual(gsdump_stats.main([str(path), "--json"]), 0)
            self.assertEqual(json.loads(out.getvalue())["vsyncs"], 1)
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                self.assertEqual(gsdump_stats.main([str(path)]), 0)
            self.assertIn("primitivas: nenhum", out.getvalue())
            path.write_bytes(b"lixo")
            with contextlib.redirect_stderr(io.StringIO()):
                self.assertEqual(gsdump_stats.main([str(path)]), 1)


if __name__ == "__main__":
    unittest.main()
