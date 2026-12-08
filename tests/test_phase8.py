"""Fase 8: lotes de funções pequenas de jogo casadas em C.

Lote 1 (20261205-155438-001-fase8-00100000): funções de jogo de até 0x40 bytes em
0x00100000..0x001019f0. Os testes que compilam usam a toolchain fixada e comparam com o asm do
splat (não leem o ELF de referência); são pulados se a toolchain não estiver instalada.
"""
from __future__ import annotations

import re
import unittest
from pathlib import Path

from tests.test_phase7 import COMPILERS, ROOT, compiled_matches_asm

BATCH1 = "20261205-155438-001-fase8-00100000"
# Raízes casadas à mão no lote 1; as demais funções do lote vieram por propagação.
BATCH1_HAND = (
    "func_00100518", "FUN_00100520", "FUN_001006d0", "FUN_00100710", "FUN_00100750",
    "FUN_001008c0", "FUN_001008e8", "FUN_00100ac0", "FUN_00100b80", "func_00100BA0",
    "func_00100BB0", "FUN_00100bd8", "FUN_00100d20", "func_00100DE0", "func_00100DF0",
    "func_00100DF8", "FUN_00100ef8", "FUN_00101448", "FUN_00101468", "func_00101538",
    "FUN_001016a0", "FUN_001016d8", "func_00101810",
)
BATCH1_PROPAGATED = (
    "FUN_00100e00", "FUN_00100d50", "func_00100DE8",
    *("func_%08X" % a for a in (*range(0x101818, 0x101880, 8), 0x1018D0)),
)


def listed() -> dict[str, list[str]]:
    rows = {}
    for raw in (ROOT / "decomp/src/functions.tsv").read_text(encoding="utf-8-sig").splitlines():
        cols = raw.split("#", 1)[0].split()
        if cols:
            rows[cols[0]] = cols
    return rows


def propagated() -> dict[str, str]:
    out = {}
    for raw in (ROOT / "decomp/src/propagation.tsv").read_text(encoding="utf-8").splitlines():
        cols = raw.split("#", 1)[0].split()
        if cols:
            out[cols[0]] = cols[1]
    return out


class Batch1Tables(unittest.TestCase):
    def test_every_candidate_is_in_c(self):
        rows, prop = listed(), propagated()
        for name in BATCH1_HAND + BATCH1_PROPAGATED:
            with self.subTest(name=name):
                self.assertIn(name, rows)
        for name in BATCH1_HAND:
            self.assertNotIn(name, prop, f"{name} é raiz casada à mão, não destino")
        for name in BATCH1_PROPAGATED:
            self.assertIn(prop.get(name), BATCH1_HAND, f"{name} sem origem no lote 1")

    def test_c_sources_have_no_instruction_asm(self):
        for name in BATCH1_HAND:
            text = (ROOT / "decomp/src" / f"{name}.c").read_text(encoding="utf-8")
            for stmt in re.findall(r"\basm\s*\(\s*\"([^\"]*)\"", text):
                self.assertRegex(stmt, r"^\.(extern|set)\b", name)
            self.assertNotIn("__asm__", text, name)

    def test_progress_line_present(self):
        plan = (ROOT / "docs/PHASE_PLAN.md").read_text(encoding="utf-8")
        self.assertIn("Phase 8 progress", plan)
        self.assertIn(BATCH1, plan)

    def test_link_uses_response_file(self):
        """Com ~1500 objetos C a linha de comando do ld passa do limite do Windows."""
        script = (ROOT / "decomp/tools/build_relocatable.ps1").read_text(encoding="utf-8")
        self.assertIn("objects.rsp", script)
        self.assertIn("'@objects.rsp'", script)
        self.assertNotRegex(script, r"-o \$linked @objects\b")


BATCH2 = "20261205-170009-001-fase8-001019f0"
# Lote 0x001019f0..0x00139980 (até 0x40 bytes): raízes casadas à mão; as gêmeas vieram por propagação.
BATCH2_HAND = (
    "func_001019F0", "FUN_00101a18", "FUN_00101aa0", "FUN_00101f88", "FUN_00101fc8", "func_001022A8",
    "func_001023B8", "func_00102B78", "func_00102D28", "func_00102DF0", "func_00102F20", "FUN_00103020",
    "FUN_00103060", "FUN_001030a0", "FUN_001031f8", "FUN_00103498", "FUN_001034c0", "func_00103568",
    "FUN_00103578", "func_00103728", "FUN_001044b0", "FUN_001049a0", "FUN_00104e78", "FUN_00106c80",
    "FUN_001085f8", "FUN_00108bc0", "FUN_00109678", "FUN_00109db0", "FUN_00109db8", "FUN_00109e28",
    "FUN_00109e30", "FUN_00109e68", "FUN_00109f38", "FUN_0010a5f0", "FUN_0010a5f8", "FUN_0010a600",
    "FUN_0010a640", "FUN_0010a648", "FUN_0010d120", "FUN_0010ec48", "FUN_0010ec50", "FUN_0010ec68",
    "FUN_00110320", "FUN_00110568", "FUN_00110580", "FUN_001105a0", "FUN_00110c58", "FUN_00110c68",
    "FUN_00110d30", "FUN_00110d68", "FUN_00110d88", "FUN_00111370", "FUN_001116f0", "FUN_00111718",
    "FUN_00111728", "FUN_00111750", "FUN_00111760", "FUN_00111770", "FUN_00111780", "func_00111AC0",
    "FUN_00112e30", "FUN_00117148", "FUN_00117160", "FUN_00117188", "FUN_00117e48", "FUN_00118290",
    "FUN_001193e8", "FUN_001193f0", "FUN_00119820", "FUN_00119880", "FUN_00119930", "FUN_00119968",
    "FUN_0011a2b8", "FUN_0011a580", "FUN_0011afd0", "FUN_0011f1f0", "FUN_00121ef0", "func_0012BD08",
    "func_0012E1B0", "func_0012E1B8", "func_0012E2E8", "FUN_00134bf8", "FUN_00136eb8",
)
BATCH2_PROPAGATED = {
    "func_00103220": "func_001019F0", "func_00102CA8": "func_00102B78",
    "func_00102CE8": "func_00102B78", "func_00136798": "func_0012E1B0",
}


RESCUE = "20261206-202123-001-fase8-repescagem"


def skipped() -> dict[str, tuple[str, str]]:
    out = {}
    for raw in (ROOT / "docs/matching/skipped.tsv").read_text(encoding="utf-8").splitlines():
        if raw.strip() and not raw.startswith("#"):
            name, batch, reason = raw.split("\t")[:3]  # 4ª coluna: categoria
            out[name] = (batch, reason)
    return out


def is_rescue_since(batch: str, first: str) -> bool:
    """`batch` é `first` ou uma repescagem posterior (os ids começam por data e hora)."""
    return batch == first or (batch.endswith("-fase8-repescagem") and batch > first)


class Batch2Tables(unittest.TestCase):
    def test_roots_and_twins_listed(self):
        rows, prop = listed(), propagated()
        for name in BATCH2_HAND:
            with self.subTest(name=name):
                self.assertIn(name, rows)
                self.assertNotIn(name, prop, f"{name} é raiz casada à mão, não destino")
        for name, origin in BATCH2_PROPAGATED.items():
            with self.subTest(name=name):
                self.assertIn(name, rows)
                self.assertEqual(prop.get(name), origin)

    def test_skipped_have_reason_and_are_not_in_c(self):
        rows = listed()
        mine = {n: r for n, (b, r) in skipped().items() if b == BATCH2}
        # As que restavam passaram para o lote da repescagem; os fragmentos órfãos viraram lacunas dead_code.
        # Uma delas pode ser casada depois: então entra em functions.tsv e sai de skipped.tsv.
        for name in ("FUN_0011af28", "func_0011BA38", "FUN_001085e0", "FUN_0010a8b0", "FUN_001105c0",
                     "FUN_001197e0", "FUN_00119840"):
            with self.subTest(name=name):
                if name in rows:
                    self.assertNotIn(name, skipped())
                else:
                    self.assertTrue(is_rescue_since(skipped()[name][0], RESCUE), skipped()[name][0])
        for name, reason in mine.items():
            with self.subTest(name=name):
                self.assertNotIn(name, rows)
                self.assertGreater(len(reason), 20)

    def test_c_sources_have_no_instruction_asm(self):
        for name in BATCH2_HAND:
            text = (ROOT / "decomp/src" / f"{name}.c").read_text(encoding="utf-8")
            for stmt in re.findall(r"\basm\s*\(\s*\"([^\"]*)\"", text):
                self.assertRegex(stmt, r"^\.(extern|set)\b", name)
            self.assertNotIn("__asm__", text, name)

    def test_progress_line_present(self):
        self.assertIn(BATCH2, (ROOT / "docs/PHASE_PLAN.md").read_text(encoding="utf-8"))


class DiffFunctionAddend(unittest.TestCase):
    """`%lo(D_x + 0x1)`: o símbolo esperado tem adendo, guardado no campo REL da instrução."""

    def setUp(self):
        import importlib.util
        spec = importlib.util.spec_from_file_location("diff_function", ROOT / "decomp/tools/diff_function.py")
        self.df = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(self.df)

    def test_split_addend(self):
        self.assertEqual(self.df.split_addend("D_003A51E8 + 0x1"), ("D_003A51E8", 1))
        self.assertEqual(self.df.split_addend("D_003A51E8"), ("D_003A51E8", 0))
        self.assertEqual(self.df.split_addend("D_x - 0x10"), ("D_x", -16))

    def test_addend_must_be_in_field(self):
        ok = self.df.reloc_symbol_ok
        lo, hi = self.df.probe.R_MIPS_LO16, self.df.probe.R_MIPS_HI16
        self.assertTrue(ok("D_x + 0x1", "D_x", lo, 0x24840001))
        self.assertFalse(ok("D_x + 0x1", "D_x", lo, 0x24840002))
        self.assertTrue(ok("D_x + 0x1", "D_x", hi, 0x3C040000))
        self.assertTrue(ok("D_x + 0x8000", "D_x", hi, 0x3C040001))
        self.assertFalse(ok("D_x + 0x1", "D_y", lo, 0x24840001))
        self.assertTrue(ok("D_x", "D_x", lo, 0x24840000))
        self.assertTrue(ok(None, None, None, 0))


BATCH3 = "20261205-170009-002-fase8-00139980"
# Lote 0x00139980..0x00164e08 (até 0x40 bytes): todas as raízes casadas à mão.
BATCH3_HAND = (
    "FUN_001399b0", "FUN_00139c08", "FUN_00139d30", "FUN_0013a588", "FUN_0013a618", "FUN_0013a638",
    "FUN_0013a658", "FUN_0013a770", "FUN_0013a800", "FUN_0013a820", "FUN_0013bd50", "FUN_0013bed8",
    "FUN_0013bf68", "FUN_0013bf88", "FUN_0013bfb0", "FUN_0013e120", "FUN_0013e748", "FUN_00140f80",
    "FUN_00140fb0", "FUN_00142c60", "FUN_00142d50", "FUN_00142d70", "FUN_00142df8", "FUN_00144250",
    "FUN_00144288", "FUN_00145d00", "FUN_00145d20", "FUN_00146030", "FUN_00147c78", "FUN_00148108",
    "FUN_001481c8", "FUN_001485d0", "FUN_00148630", "FUN_00148668", "FUN_00148758", "FUN_00148cc8",
    "FUN_00148cd8", "FUN_00148dd0", "FUN_00148dd8", "FUN_0014b6a8", "FUN_0014b6e0", "FUN_0014d3c0",
    "FUN_0014d408", "FUN_0014d500", "FUN_0014df28", "FUN_0014e6b8", "FUN_0014fe18", "FUN_0014fe28",
    "FUN_001552b8", "FUN_00155760", "FUN_00155c58", "FUN_001578b8", "FUN_001581f8", "FUN_001594b8",
    "FUN_0015af78", "FUN_0015ce50", "FUN_0015e478", "FUN_0015e490", "FUN_0015e4c0", "FUN_0015e6a0",
    "FUN_0015e758", "FUN_0015e790", "FUN_0015f4a8", "FUN_0015f4d0", "FUN_0015f5f8", "FUN_00160408",
    "FUN_00160d30", "func_0013F7A0", "func_0013F7B0", "func_0013F7C0", "func_0013F7D0", "func_0013F7E0",
    "func_0013F7F0", "func_0014FEC0", "func_0015B970", "func_0015E750", "FUN_00139980", "FUN_00139bd8",
    "FUN_0013bc00", "FUN_0013f770", "FUN_0013faf0", "FUN_00147e10",
)
# Thunks de chamada virtual pulados no lote anterior e casados com a regra vcall-dup-branch.
BATCH3_UNSKIPPED = (
    "FUN_0011ba08", "FUN_0011dcf8", "FUN_0011e9a0", "FUN_0011fe08", "FUN_00120a40", "FUN_00121dd0",
    "FUN_001333c0",
)
BATCH3_PROPAGATED = {
    "FUN_00320d58": "FUN_00146030", "FUN_001bd9e0": "FUN_00147c78",
    "FUN_0038c8f0": "FUN_0015e490", "func_00383A20": "func_0015E750",
}


class Batch3Tables(unittest.TestCase):
    def test_roots_listed_and_unskipped(self):
        rows, prop, skip = listed(), propagated(), skipped()
        for name in (*BATCH3_HAND, *BATCH3_UNSKIPPED):
            with self.subTest(name=name):
                self.assertIn(name, rows)
                self.assertNotIn(name, prop, f"{name} é raiz casada à mão, não destino")
                self.assertNotIn(name, skip, f"{name} está em C e não pode continuar pulada")
        for name, origin in BATCH3_PROPAGATED.items():
            with self.subTest(name=name):
                self.assertIn(name, rows)
                self.assertEqual(prop.get(name), origin)

    def test_skipped_have_reason_and_are_not_in_c(self):
        rows = listed()
        mine = {n: r for n, (b, r) in skipped().items() if b == BATCH3}
        # 36 when the batch ended; its 31 orphan fragments later became dead_code gaps
        # (docs/census/dead_code.tsv) and the other 5 were moved to the rescue batch.
        # Any of them may be matched later: then it is in functions.tsv and not in skipped.tsv.
        for name in ("FUN_00147e28", "FUN_00148788", "FUN_0014f820", "FUN_0015e6d8", "FUN_0015e718"):
            with self.subTest(name=name):
                if name in rows:
                    self.assertNotIn(name, skipped())
                else:
                    self.assertTrue(is_rescue_since(skipped()[name][0], RESCUE), skipped()[name][0])
        for name, reason in mine.items():
            with self.subTest(name=name):
                self.assertNotIn(name, rows)
                self.assertGreater(len(reason), 20)

    def test_c_sources_have_no_instruction_asm(self):
        for name in (*BATCH3_HAND, *BATCH3_UNSKIPPED):
            text = (ROOT / "decomp/src" / f"{name}.c").read_text(encoding="utf-8")
            for stmt in re.findall(r"\basm\s*\(\s*\"([^\"]*)\"", text):
                self.assertRegex(stmt, r"^\.(extern|set)\b", name)
            self.assertNotIn("__asm__", text, name)

    def test_progress_line_and_map_entry(self):
        self.assertIn(BATCH3, (ROOT / "docs/PHASE_PLAN.md").read_text(encoding="utf-8"))
        ids = [l.split("\t")[0] for l in (ROOT / "decomp/toolchain/codegen/map.tsv").read_text(encoding="utf-8").splitlines()
               if l.strip() and not l.startswith("#")]
        self.assertNotIn("vcall-dup-branch", ids)  # obsoleta com a flag fixada
        self.assertIn("vcall-dup-branch", (ROOT / "docs/CODEGEN_MAP.md").read_text(encoding="utf-8"))


@unittest.skipUnless(COMPILERS.is_dir(), "toolchain fixada ausente")
class Batch3Compile(unittest.TestCase):
    def test_roots_twins_and_unskipped_match(self):
        rows = listed()
        for name in (*BATCH3_HAND, *BATCH3_UNSKIPPED, *BATCH3_PROPAGATED):
            with self.subTest(name=name):
                _n, start, end, src = rows[name]
                self.assertTrue(compiled_matches_asm(ROOT / "decomp/src" / src, name, int(start, 0), int(end, 0)))


@unittest.skipUnless(COMPILERS.is_dir(), "toolchain fixada ausente")
class Batch2Compile(unittest.TestCase):
    def test_roots_and_twins_match(self):
        rows = listed()
        for name in (*BATCH2_HAND, *BATCH2_PROPAGATED):
            with self.subTest(name=name):
                _n, start, end, src = rows[name]
                self.assertTrue(compiled_matches_asm(ROOT / "decomp/src" / src, name, int(start, 0), int(end, 0)))


@unittest.skipUnless(COMPILERS.is_dir(), "toolchain fixada ausente")
class Batch1Compile(unittest.TestCase):
    def test_hand_roots_match(self):
        rows = listed()
        for name in BATCH1_HAND:
            with self.subTest(name=name):
                _n, start, end, src = rows[name]
                self.assertTrue(compiled_matches_asm(ROOT / "decomp/src" / src, name, int(start, 0), int(end, 0)))

    def test_propagated_match(self):
        rows = listed()
        for name in BATCH1_PROPAGATED:
            with self.subTest(name=name):
                _n, start, end, src = rows[name]
                self.assertTrue(compiled_matches_asm(ROOT / "decomp/src" / src, name, int(start, 0), int(end, 0)))


if __name__ == "__main__":
    unittest.main()
