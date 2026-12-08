import contextlib
import io
import lzma
import os
import struct
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import gsdump  # noqa: E402


def transfer(path, data):
    return struct.pack("<BBI", 0, path, len(data)) + data


def build(packets=b"", state=b"S" * 64, serial=b"TEST-00000", screenshot=b"\x01\x02\x03\x04"):
    """A synthetic dump with the documented layout."""
    header_size = 36 + len(serial) + len(screenshot)
    header = struct.pack("<9I", 9, len(state), 36, len(serial), 0x1234, 2, 1, 36 + len(serial), len(screenshot))
    return (struct.pack("<II", 0xFFFFFFFF, header_size) + header + serial + screenshot
            + state + bytes(8192) + packets)


PACKETS = (transfer(1, b"a" * 16) + transfer(2, b"b" * 32) + transfer(3, b"c" * 16)
           + struct.pack("<BB", 1, 1) + struct.pack("<BI", 2, 5) + b"\x03" + bytes(8192))


class GsDumpTest(unittest.TestCase):
    def test_round_trip(self):
        dump = gsdump.parse(build(PACKETS))
        self.assertEqual((dump.serial, dump.header["state_version"], dump.header["crc"]), ("TEST-00000", 9, 0x1234))
        self.assertEqual((len(dump.state), len(dump.registers)), (64, 8192))
        self.assertEqual([(p.kind, p.value, len(p.data)) for p in dump.packets],
                         [(0, "PATH2", 16), (0, "PATH3", 32), (0, "PATH1", 16), (1, 1, 0), (2, 5, 0), (3, None, 8192)])

    def test_files_plain_and_xz_are_not_changed(self):
        raw = build(PACKETS)
        with tempfile.TemporaryDirectory() as tmp:
            for name, content in (("a.gs", raw), ("a.gs.xz", lzma.compress(raw))):
                path = Path(tmp) / name
                path.write_bytes(content)
                os.utime(path, ns=(10**18, 10**18))
                self.assertEqual(len(gsdump.load(path).packets), 6)
                self.assertEqual((path.read_bytes(), path.stat().st_mtime_ns), (content, 10**18))
            self.assertEqual(sorted(p.name for p in Path(tmp).iterdir()), ["a.gs", "a.gs.xz"])
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                self.assertEqual(gsdump.main([str(Path(tmp) / "a.gs")]), 0)
            self.assertIn("transfer=3 vsync=1 readfifo=1 registers=1", out.getvalue())

    def assertRefused(self, data, message):
        with self.assertRaisesRegex(gsdump.DumpError, message):
            gsdump.parse(data)

    def test_truncated(self):
        raw = build(transfer(1, b"a" * 16))
        for size in (4, 20, 80, len(raw) - 8192 - 22 - 1, len(raw) - 1, len(raw) - 19):
            self.assertRefused(raw[:size], "truncado")

    def test_refused_formats(self):
        self.assertRefused(build(b"\x07"), "id de pacote desconhecido: 7")
        self.assertRefused(build(transfer(0, b"a" * 16)), "path 0")
        self.assertRefused(build(transfer(4, b"a" * 16)), "path de Transfer desconhecido")
        self.assertRefused(struct.pack("<II", 0x1234, 100) + bytes(100), "formato antigo")
        self.assertRefused(struct.pack("<II", 0xFFFFFFFF, 8) + bytes(8), "header_size")
        bad = bytearray(build())
        struct.pack_into("<I", bad, 8 + 12, 10_000)  # serial_size
        self.assertRefused(bytes(bad), "serial fora do cabeçalho")

    def test_compression_errors(self):
        with self.assertRaisesRegex(gsdump.DumpError, "zst"):
            gsdump.decompress(gsdump.ZSTD_MAGIC + bytes(8), "a.gs")
        with self.assertRaisesRegex(gsdump.DumpError, "zst"):
            gsdump.decompress(b"", "a.gs.zst")
        with self.assertRaisesRegex(gsdump.DumpError, "xz"):
            gsdump.decompress(lzma.compress(build())[:-20], "a.gs.xz")
        with contextlib.redirect_stderr(io.StringIO()):
            self.assertEqual(gsdump.main(["não-existe.gs"]), 1)


def local_dumps():
    directory = Path(os.environ.get("JLH_GS_DUMPS", ROOT / "local-data/gs-dumps"))
    return sorted(p for p in directory.glob("*.gs*") if p.name.endswith((".gs", ".gs.xz")))


@unittest.skipUnless(local_dumps(), "sem dumps reais em local-data/gs-dumps")
class LocalDumpTest(unittest.TestCase):
    def test_full_parse(self):
        import gsdump_stats
        for path in local_dumps():
            with self.subTest(path.name):
                dump = gsdump.load(path)
                # Room for the assumed VRAM block (4 MiB) and its 84 trailing bytes.
                self.assertGreaterEqual(len(dump.state), 4 * 1024 * 1024 + 84)
                stats = gsdump_stats.collect(dump)
                self.assertFalse(any(p["incompleto"] for p in stats["paths"].values()))


if __name__ == "__main__":
    unittest.main()
