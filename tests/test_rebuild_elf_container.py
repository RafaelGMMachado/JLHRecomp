import struct
import unittest

from decomp.tools.rebuild_elf_container import generate_source, load_segment_bounds


class ElfContainerSourceTests(unittest.TestCase):
    def fixture(self):
        data = bytearray(0x300D0C)
        data[16:0x1000] = b"H" * (0x1000 - 16)
        data[0x1000:0x1000 + 0x2FA828] = b"S" * 0x2FA828
        data[0x1000 + 0x2FA828:0x1000 + 0x2FA828 + 4] = b"TAIL"
        data[:16] = b"\x7fELF\x01\x01\x01" + bytes(9)
        struct.pack_into("<HHIIIIIHHHHHH", data, 16, 2, 8, 1, 0x31BFB8, 52, 0x3008D4, 0x20924001, 52, 32, 1, 40, 27, 26)
        struct.pack_into("<IIIIIIII", data, 52, 1, 0x1000, 0x100000, 0x100000, 0x2FA828, 0x616474, 7, 0x1000)
        return bytes(data)

    def test_source_uses_rebuilt_segment_and_materializes_container(self):
        source = generate_source(self.fixture())
        self.assertIn('.incbin "local-data/build/ee-entry/entry.bin"', source)
        self.assertEqual(1, source.count(".incbin"))
        self.assertIn("# ELF header and prefix: ELF file offset 0x00000000", source)
        self.assertIn("# Non-loaded sections and section table: ELF file offset 0x002fb828, 21732 fixed bytes", source)
        self.assertIn("0x54, 0x41, 0x49, 0x4c", source)
        self.assertNotIn("0x53, 0x53, 0x53, 0x53", source)

    def test_rejects_unexpected_segment_layout(self):
        reference = bytearray(self.fixture())
        struct.pack_into("<I", reference, 52 + 16, 0x2FA827)
        with self.assertRaises(ValueError):
            load_segment_bounds(bytes(reference))


if __name__ == "__main__":
    unittest.main()
