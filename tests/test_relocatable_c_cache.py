from __future__ import annotations

import re
import tempfile
import threading
import unittest
from pathlib import Path
from unittest import mock

from decomp.tools import relocatable_c as rc

FUNCS = [("FUN_00100000", 0x100000, 0x100008, "a.c", 8), ("FUN_00100010", 0x100010, 0x100020, "b.c", 16),
         ("FUN_00100030", 0x100030, 0x100034, "c.c", 4), ("FUN_00100040", 0x100040, 0x100048, "d.c", 8)]
ASM = "".join(f".section .text.code_{s:08x}, \"ax\",@progbits\nglabel {n}\n  nop\n" for n, s, _e, _c, _z in FUNCS)


class Env:
    """Temp tree plus a fake compiler; counts compilations and can inject failures."""

    def __init__(self, root: Path):
        self.root = root
        self.src = root / "src"
        self.src.mkdir()
        self.tools = root / "tools"
        self.tools.mkdir()
        (self.tools / "driver").write_bytes(b"driver1")
        (self.tools / "as").write_bytes(b"as1")
        self.compiler = {"id": "fake", "kind": "windows", "driver": str(self.tools / "driver"),
                         "assembler": str(self.tools / "as")}
        self.lock = threading.Lock()
        self.compiles: list[str] = []
        self.fail: set[str] = set()
        self.cache = root / "cache"
        self.tool_hash = "T1"
        for n, _s, _e, c, size in FUNCS:
            (self.src / c).write_text(f"size={size}\nbody {n}\n", encoding="utf-8")
        self.asm = root / "000000.s"
        self.asm.write_text(ASM, encoding="utf-8")
        self.write_tsv(FUNCS)

    def write_tsv(self, funcs):
        (self.root / "functions.tsv").write_text(
            "".join(f"{n} {s:#x} {e:#x} {c}\n" for n, s, e, c, _z in funcs), encoding="utf-8")

    def compile_s(self, cand, src, flags, out, mode="-S"):
        text = Path(src).read_text(encoding="utf-8")
        name = re.search(r"body (\S+)", text).group(1)
        with self.lock:
            self.compiles.append(name)
        if name in self.fail:
            return False, f"erro em {name}"
        out.write_text(f".text\n{text}", encoding="utf-8")
        return True, ""

    @staticmethod
    def sn_assemble(exe, s, o):
        o.write_bytes(Path(s).read_bytes())
        return True, ""

    @staticmethod
    def object_function(o, name):
        size = int(re.search(rb"size=(\d+)", Path(o).read_bytes()).group(1))
        return bytes(size), [], None, []

    def run(self, work: Path, jobs=1, cache=True, stats=None):
        stats = {} if stats is None else stats
        with mock.patch.object(rc.probe, "candidates", return_value=[dict(self.compiler, id="sn-2.95.3-136+loop6")]), \
             mock.patch.object(rc.probe, "compile_s", self.compile_s), \
             mock.patch.object(rc.probe, "sn_assemble", self.sn_assemble), \
             mock.patch.object(rc.probe, "object_function", self.object_function), \
             mock.patch.object(rc.probe, "elf_sections", lambda data: []), \
             mock.patch.object(rc, "self_hash", lambda: self.tool_hash):
            return rc.prepare(self.asm, self.root / "functions.tsv", self.src, work, Path("x"), False,
                              self.cache if cache else None, jobs, stats)


def snapshot(work: Path):
    return {p.name: p.read_bytes() for p in sorted(work.iterdir())}


class CacheTests(unittest.TestCase):
    def setUp(self):
        self._tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self._tmp.cleanup)
        self.env = Env(Path(self._tmp.name))

    def run_work(self, name, **kw):
        stats = {}
        work = self.env.root / name
        out = self.env.run(work, stats=stats, **kw)
        return work, out, stats

    def test_hit_does_not_recompile_and_output_is_identical(self):
        work1, _, st1 = self.run_work("w1")
        self.assertEqual((st1["hits"], st1["misses"]), (0, 4))
        self.env.compiles.clear()
        work2, _, st2 = self.run_work("w2")
        self.assertEqual(self.env.compiles, [])
        self.assertEqual((st2["hits"], st2["misses"]), (4, 0))
        self.assertEqual(snapshot(work1).keys(), snapshot(work2).keys())
        self.assertEqual(snapshot(work1), snapshot(work2))

    def test_no_cache_matches_cached_output(self):
        work1, _, _ = self.run_work("w1", cache=False)
        work2, _, _ = self.run_work("w2")
        self.assertEqual(snapshot(work1), snapshot(work2))

    def test_source_change_invalidates_only_that_function(self):
        self.run_work("w1")
        self.env.compiles.clear()
        (self.env.src / "b.c").write_text("size=16\nbody FUN_00100010\n// changed\n", encoding="utf-8")
        self.run_work("w2")
        self.assertEqual(self.env.compiles, ["FUN_00100010"])

    def test_range_change_invalidates(self):
        self.run_work("w1")
        self.env.compiles.clear()
        shifted = [(n, s + (0x1000 if n == "FUN_00100030" else 0), e + (0x1000 if n == "FUN_00100030" else 0), c, z)
                   for n, s, e, c, z in FUNCS]
        self.env.write_tsv(shifted)
        self.env.asm.write_text(ASM.replace("code_00100030", "code_00101030"), encoding="utf-8")
        self.run_work("w2")
        self.assertEqual(self.env.compiles, ["FUN_00100030"])

    def test_key_depends_on_flags_range_tool_and_includes(self):
        src = self.env.src / "a.c"
        flags = rc.probe.PINNED_FLAGS
        base = rc.cache_key("f", 0x10, 0x20, src, flags, "T")
        self.assertNotEqual(base, rc.cache_key("f", 0x10, 0x20, src, "-O2 -G8", "T"))  # flag anterior
        self.assertNotEqual(base, rc.cache_key("f", 0x10, 0x24, src, flags, "T"))
        self.assertNotEqual(base, rc.cache_key("f", 0x14, 0x20, src, flags, "T"))
        self.assertNotEqual(base, rc.cache_key("g", 0x10, 0x20, src, flags, "T"))
        self.assertNotEqual(base, rc.cache_key("f", 0x10, 0x20, src, flags, "U"))
        self.assertEqual(base, rc.cache_key("f", 0x10, 0x20, src, flags, "T"))
        inc = self.env.src / "h.h"
        inc.write_text("1", encoding="utf-8")
        src.write_text('#include "h.h"\nsize=8\n', encoding="utf-8")
        k1 = rc.cache_key("f", 0x10, 0x20, src, flags, "T")
        inc.write_text("2", encoding="utf-8")
        self.assertNotEqual(k1, rc.cache_key("f", 0x10, 0x20, src, flags, "T"))

    def test_tool_hash_change_invalidates_everything(self):
        self.run_work("w1")
        self.env.compiles.clear()
        self.env.tool_hash = "T2"
        self.run_work("w2")
        self.assertEqual(sorted(self.env.compiles), sorted(f[0] for f in FUNCS))

    def test_compiler_binary_change_invalidates(self):
        self.run_work("w1")
        self.env.compiles.clear()
        (self.env.tools / "as").write_bytes(b"as2")
        self.run_work("w2")
        self.assertEqual(len(self.env.compiles), 4)

    def test_corrupted_or_truncated_entry_is_a_miss(self):
        self.run_work("w1")
        entries = sorted(self.env.cache.rglob("*.bin"))
        self.assertEqual(len(entries), 4)
        entries[0].write_bytes(entries[0].read_bytes()[:-5])           # truncated
        data = bytearray(entries[1].read_bytes())
        data[-1] ^= 0xFF
        entries[1].write_bytes(bytes(data))                            # flipped byte
        entries[2].write_bytes(b"garbage")                             # not an entry
        self.env.compiles.clear()
        work2, _, st = self.run_work("w2")
        self.assertEqual(len(self.env.compiles), 3)
        self.assertEqual((st["hits"], st["misses"]), (1, 3))
        work3, _, st3 = self.run_work("w3")                            # entries were rewritten
        self.assertEqual(st3["hits"], 4)
        self.assertEqual(snapshot(work2), snapshot(work3))

    def test_cheap_checks_run_on_hit(self):
        self.run_work("w1")
        # An entry whose object no longer matches the range (size) must not be accepted.
        shrunk = [(n, s, e - (4 if n == "FUN_00100010" else 0), c, z) for n, s, e, c, z in FUNCS]
        self.env.write_tsv(shrunk)
        with self.assertRaises(SystemExit) as cm:
            self.run_work("w2")
        self.assertIn("tamanho compilado", str(cm.exception))

    def test_jtbl_check_precedes_cache(self):
        self.run_work("w1")
        self.env.asm.write_text(ASM + "nonmatching FUN_00100000, 0x8\njtbl_00200000\n", encoding="utf-8")
        with self.assertRaises(SystemExit) as cm:
            self.run_work("w2")
        self.assertIn("jtbl_", str(cm.exception))

    def test_jobs_1_and_4_identical(self):
        w1, (_p1), _ = self.run_work("w1", jobs=1, cache=False)
        w4, (_p4), _ = self.run_work("w4", jobs=4, cache=False)
        self.assertEqual(snapshot(w1), snapshot(w4))
        out1 = self.env.run(self.env.root / "x1", jobs=1, cache=False)
        out4 = self.env.run(self.env.root / "x4", jobs=4, cache=False)
        self.assertEqual([p.name for p in out1[1]], [p.name for p in out4[1]])
        self.assertEqual([p.name for p in out1[1]], [f"{f[0]}.o" for f in FUNCS])
        self.assertEqual(out1[0].read_bytes(), out4[0].read_bytes())

    def test_error_is_from_first_failing_function_in_order(self):
        self.env.fail = {"FUN_00100040", "FUN_00100010", "FUN_00100030"}
        for jobs in (1, 4):
            with self.assertRaises(SystemExit) as cm:
                self.run_work(f"w{jobs}", jobs=jobs, cache=False)
            self.assertIn("FUN_00100010", str(cm.exception))

    def test_concurrent_store_leaves_valid_entry(self):
        key = "ab" + "0" * 62
        parts = {"o": b"o" * 10, "s": b"s", "section.s": b"t"}
        threads = [threading.Thread(target=rc.cache_store, args=(self.env.cache, key, parts)) for _ in range(8)]
        for t in threads:
            t.start()
        for t in threads:
            t.join()
        self.assertEqual(rc.cache_load(self.env.cache, key), parts)
        self.assertEqual(list(self.env.cache.rglob("*.tmp")), [])


if __name__ == "__main__":
    unittest.main()
