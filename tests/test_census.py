"""Regression tests for decomp/tools/census.py output and region application."""
from __future__ import annotations

import json
import os
import re
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CENSUS = ROOT / "decomp/tools/census.py"

ONE_FUNC = (
    ".section .text, \"ax\"\n"
    "nonmatching FUN_00100000, 0x29ffd8\n"
    "glabel FUN_00100000\n"
    "    /* 0 00100000 00000000 */ nop\n"
    "endlabel FUN_00100000\n"
)

# Two functions with an orphan `addiu $sp` after the first one's jr $ra + delay slot,
# followed by one zero word before the aligned second function.
TWO_FUNCS = (
    "nonmatching FUN_00100000, 0x8\n"
    "glabel FUN_00100000\n"
    "    /* 0 00100000 0800E003 */ jr $ra\n"
    "    /* 4 00100004 00000000 */  nop\n"
    "endlabel FUN_00100000\n"
    "FRAG_OPEN"
    "    /* 8 00100008 1000BD27 */ addiu $sp, $sp, 0x10\n"
    "FRAG_CLOSE"
    "    /* C 0010000C 00000000 */ nop\n"
    ".align 3\n"
    "nonmatching FUN_00100010, 0x29ffc8\n"
    "glabel FUN_00100010\n"
    "    /* 10 00100010 00000000 */ nop\n"
    "endlabel FUN_00100010\n"
)
DEAD = "# comentário\n0x00100008\t0x4\tresto órfão após jr $ra de FUN_00100000\n"


def two_funcs(labelled: bool = False) -> str:
    if labelled:
        return (TWO_FUNCS.replace("FRAG_OPEN", "nonmatching func_00100008, 0x4\nglabel func_00100008\n")
                .replace("FRAG_CLOSE", "endlabel func_00100008\n"))
    return TWO_FUNCS.replace("FRAG_OPEN", "").replace("FRAG_CLOSE", "")


class CensusTests(unittest.TestCase):
    def run_census(self, origin: str = "unknown", evidence: str = "", existing_report: str = "",
                   asm: str = ONE_FUNC, dead_code: str = ""):
        with tempfile.TemporaryDirectory() as tmp:
            d = Path(tmp)
            (d / "asm.s").write_text(asm, encoding="utf-8")
            (d / "dead_code.tsv").write_text(dead_code, encoding="utf-8")
            (d / "regions.tsv").write_text(
                f"0x00100000\t0x0039ffd8\t{origin}\t{evidence}\n" if origin != "unknown" else "",
                encoding="utf-8",
            )
            (d / "c.tsv").write_text("", encoding="utf-8")
            (d / "symbols.txt").write_text("FUN_00100000 = 0x00100000; // type:func\n", encoding="utf-8")
            out_json, out_md = d / "functions.json", d / "FUNCTION_CENSUS.md"
            if existing_report:
                out_md.write_text(existing_report, encoding="utf-8")
            result = subprocess.run(
                [sys.executable, str(CENSUS), "--asm", str(d / "asm.s"), "--regions", str(d / "regions.tsv"),
                 "--c-list", str(d / "c.tsv"), "--symbols", str(d / "symbols.txt"), "--json", str(out_json),
                 "--markdown", str(out_md), "--dead-code", str(d / "dead_code.tsv")],
                capture_output=True, text=True, encoding="utf-8",
                env={**os.environ, "PYTHONIOENCODING": "utf-8"},
            )
            if result.returncode:
                return result, None, None
            return result, json.loads(out_json.read_text(encoding="utf-8")), out_md.read_text(encoding="utf-8")

    def test_exact_text_coverage_and_function_gaps(self):
        result, census, report = self.run_census()
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(census["text_start"], "0x00100000")
        self.assertEqual(census["text_end"], "0x0039ffd8")
        self.assertEqual(len(census["functions"]), 1)
        self.assertEqual(census["functions"][0]["size"], 0x29FFD8)
        self.assertEqual(census["gaps"], [])
        self.assertEqual(census["functions"][0]["origin"], "unknown")
        self.assertIn("Fronteiras coincidentes com Ghidra: 1", report)
        self.assertIn("Status: c 0 funções / 0 bytes; asm 1 funções / 2752472 bytes.", report)

    def test_non_unknown_origin_requires_reviewed_region_evidence(self):
        result, census, _ = self.run_census("sdk", "fixture symbol reference")
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(census["functions"][0]["origin"], "sdk")
        self.assertEqual(census["functions"][0]["evidence"], "fixture symbol reference")

    def test_regeneration_preserves_reviewed_ranges_supplement(self):
        result, _census, report = self.run_census(existing_report="# Old\n\n## Reviewed ranges\n\nKeep this note.\n")
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn("## Reviewed ranges\n\nKeep this note.", report)

    def test_dead_code_list_splits_gap(self):
        result, census, report = self.run_census(asm=two_funcs(), dead_code=DEAD)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual([f["name"] for f in census["functions"]], ["FUN_00100000", "FUN_00100010"])
        self.assertEqual(census["gaps"], [
            {"start": "0x00100008", "size": 4, "kind": "dead_code",
             "note": "resto órfão após jr $ra de FUN_00100000"},
            {"start": "0x0010000c", "size": 4, "kind": "padding",
             "note": "lacuna entre funções; bytes validados pelo check_census.py"},
        ])
        self.assertIn("`dead_code` (1 trechos, 4 bytes)", report)

    def test_without_list_gap_stays_padding(self):
        result, census, _ = self.run_census(asm=two_funcs())
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual([g["kind"] for g in census["gaps"]], ["padding"])
        self.assertEqual(census["gaps"][0]["size"], 8)

    def test_dead_code_relabelled_as_function_is_rejected(self):
        result, _census, _ = self.run_census(asm=two_funcs(labelled=True), dead_code=DEAD)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("rótulos do splat recriados", result.stderr)

    def test_dead_code_crossing_function_is_rejected(self):
        result, _census, _ = self.run_census(asm=two_funcs(), dead_code="0x00100008\t0xC\tlongo demais\n")
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("cruza fronteira", result.stderr)


class RepositoryDeadCodeTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        from tests.asm_support import ensure_asm
        ensure_asm()

    """The versioned dead_code list must agree with splat assembly, census and skipped list."""

    def test_versioned_dead_code_is_consistent(self):
        entries = []
        for raw in (ROOT / "docs/census/dead_code.tsv").read_text(encoding="utf-8").splitlines():
            if raw.strip() and not raw.startswith("#"):
                start, size, _note = raw.split("\t")
                entries.append((int(start, 16), int(size, 16)))
        self.assertEqual(len(entries), 350)  # 70 (1st task) + 205 (2nd task) + 75 (3rd task)
        census = json.loads((ROOT / "docs/census/functions.json").read_text(encoding="utf-8"))
        dead = {(int(g["start"], 16), g["size"]) for g in census["gaps"] if g["kind"] == "dead_code"}
        self.assertEqual(dead, set(entries))
        asm = (ROOT / "decomp/asm/cod/000000.s").read_text(encoding="utf-8")
        skipped = (ROOT / "docs/matching/skipped.tsv").read_text(encoding="utf-8")
        # o motivo (3ª coluna) não começa com "fragmento"; a categoria (4ª) pode ser fragmento
        self.assertFalse([r for r in skipped.splitlines() if r.split("\t")[2:3] and r.split("\t")[2].startswith("fragmento")])
        # O assembly é varrido uma vez só: uma busca por endereço levava mais que o limite da suíte.
        labels = set(re.findall(r"(?m)^(?:nonmatching|glabel|endlabel)\s+(\w+)", asm))
        present = set(re.findall(r"(?:/\*|\.word\s+0x[0-9A-F]{8}\s+#)\s*[0-9A-F]+\s+([0-9A-F]{8})(?=\s)", asm))
        referenced = set(re.findall(r"(?:\.L|func_|D_)([0-9A-F]{8})\b", asm))
        for start, size in entries:
            name = f"func_{start:08X}"
            self.assertNotIn(name, labels)
            self.assertNotIn(name + "\t", skipped)
            for addr in range(start, start + size, 4):
                # The instruction is still in the assembly stream (as .word, so span parsers stop at endlabel) ...
                self.assertTrue(f"{addr:08X}" in present, hex(addr))
                # ... and nothing branches to it, calls it or names it.
                self.assertFalse(f"{addr:08X}" in referenced, hex(addr))

    def test_kept_fragments_stay_functions_with_proof(self):
        census = json.loads((ROOT / "docs/census/functions.json").read_text(encoding="utf-8"))
        names = {f["name"]: f for f in census["functions"]}
        asm = (ROOT / "decomp/asm/cod/000000.s").read_text(encoding="utf-8")
        skipped = (ROOT / "docs/matching/skipped.tsv").read_text(encoding="utf-8")
        rows = [r.split("\t") for r in (ROOT / "docs/matching/kept_fragments.tsv").read_text(encoding="utf-8").splitlines()
                if r.strip() and not r.startswith("#")]
        self.assertEqual([r[0] for r in rows], ["FUN_001b1908", "FUN_001e45f8"])
        for name, proof in rows:
            self.assertGreaterEqual(len(proof), 20)
            self.assertIn(name, names)
            self.assertTrue(re.search(rf"(?m)^glabel\s+{name}[ \t\r]*$", asm), name)
        # the pointer that justifies keeping FUN_001b1908 is still in the assembly
        self.assertIn("%hi(FUN_001b1908)", asm)

    def test_trimmed_starts(self):
        census = json.loads((ROOT / "docs/census/functions.json").read_text(encoding="utf-8"))
        names = {f["name"]: int(f["start"], 16) for f in census["functions"]}
        dead = {int(g["start"], 16): g["size"] for g in census["gaps"] if g["kind"] == "dead_code"}
        asm = (ROOT / "decomp/asm/cod/000000.s").read_text(encoding="utf-8")
        skipped = (ROOT / "docs/matching/skipped.tsv").read_text(encoding="utf-8")
        rows = [r.split("\t") for r in (ROOT / "docs/matching/trimmed_starts.tsv").read_text(encoding="utf-8").splitlines()
                if r.strip() and not r.startswith("#")]
        self.assertEqual(len(rows), 69)
        for old, new, start, proof in rows:
            with self.subTest(old=old):
                begin, entry = int(old.split("_")[1], 16), int(start, 16)
                self.assertEqual(new, f"func_{entry:08X}")
                self.assertEqual(names[new], entry)
                self.assertNotIn(old, names)
                self.assertEqual(dead[begin], entry - begin)
                self.assertIsNone(re.search(rf"\b({old}|D_{entry:08X})\b", asm))
                self.assertNotRegex(skipped, rf"(?m)^({old}|{new})\t")
                self.assertGreater(len(proof), 20)


if __name__ == "__main__":
    unittest.main()
