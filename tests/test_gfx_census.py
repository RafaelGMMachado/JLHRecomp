import contextlib
import io
import json
import re
import sys
import tempfile
import unittest
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import gfx_census  # noqa: E402

NOP = (gfx_census.LOWER_NOP, 0x000002FF)
BASE = 0x00400000


def branch(slot, target):
    return (0x40000000 | ((target - (2 * slot + 1)) & 0x7FF), 0x000002FF)


def chain(instructions):
    """One `end` DMA tag followed by MPG uploads of at most 256 instructions."""
    stream = []
    for first in range(0, len(instructions), 256):
        part = instructions[first:first + 256]
        stream.append(0x4A000000 | ((len(part) & 0xFF) << 16) | first)
        for lower, upper in part:
            stream += [lower, upper]
    stream = [0] + stream  # VIF NOP in the tag's upper half
    while (len(stream) - 2) % 4:
        stream.append(0)
    return [0x70000000 | (len(stream) - 2) // 4, 0] + stream


# Table: slot 0 branches, slot 1 is empty, slot 2 branches; then code with one XGKICK
# and one float immediate (I bit) that looks like XGKICK and a branch.
PROGRAM = [branch(0, 6), NOP, NOP, NOP, branch(2, 8), NOP,
           (0x800006FC, 0x000002FF), (0x01000000, 0x000002FF),
           (0x800006FC, 0x800002FF), (0x40000000, 0x800002FF)]


def vutext(words, section=".vutext.x"):
    lines = [f'.section {section},"ax",@progbits']
    for i in range(0, len(words), 4):
        part = ", ".join(f"0x{w:08x}" for w in words[i:i + 4])
        lines.append(f"    .word {part}  # 0x{BASE + 4 * i:08x}")
    return "\n".join(lines) + "\n"


def text(start, *body):
    lines = []
    for i, instruction in enumerate(body):
        lines.append(f"    /* {4 * i:X} {start + 4 * i:08X} 00000000 */  {instruction}")
    return "\n".join(lines) + "\n"


def sample(directory: Path):
    asm = directory / "asm"
    asm.mkdir()
    (asm / "code.s").write_text(
        text(0x00100000, "lui        $v0, (0x1000A000 >> 16)", "ori        $v0, $v0, (0x1000A000 & 0xFFFF)",
             "lui        $a1, %hi(D_00400000)", "addiu      $a1, $a1, %lo(D_00400000)",
             "lui        $v1, (0x50000000 >> 16)", "jal        FUN_0034a540", " addiu     $a0, $zero, 0x1")
        + text(0x00100100, "lui        $v0, 0x1001", "lw         $v1, -0x7000($v0)",
               "lui        $at, (0x12000007 >> 16)", "ori        $at, $at, (0x12000007 & 0xFFFF)",
               "vcallms    0x10"), encoding="utf-8")
    (asm / "vu.s").write_text(vutext(chain(PROGRAM)), encoding="utf-8")
    functions = [{"name": "FUN_a", "start": "0x00100000", "size": 0x40, "origin": "game", "status": "asm"},
                 {"name": "FUN_b", "start": "0x00100100", "size": 0x20, "origin": "sdk", "status": "c"}]
    (directory / "functions.json").write_text(json.dumps({"functions": functions}), encoding="utf-8")
    (directory / "closure.tsv").write_text("raiz\tbytes\tbytes_c\tpct_bytes_c\nrender\t100\t10\t10.0\n", encoding="utf-8")
    (directory / "blockers.tsv").write_text(
        "funcao\ttamanho\tbytes_desbloqueados\traizes\nFUN_a\t64\t64\tentrada,render\n", encoding="utf-8")
    return ["--asm", str(asm), "--census", str(directory / "functions.json"),
            "--closure", str(directory / "closure.tsv"), "--blockers", str(directory / "blockers.tsv"),
            "--out", str(directory / "out/gfx.tsv")]


def run(args):
    err = io.StringIO()
    with contextlib.redirect_stdout(io.StringIO()), contextlib.redirect_stderr(err):
        return gfx_census.main(args), err.getvalue()


class CensusTest(unittest.TestCase):
    def test_synthetic_census(self):
        with tempfile.TemporaryDirectory() as tmp:
            args = sample(Path(tmp))
            self.assertEqual(run(args)[0], 0)
            rows = [line.split("\t") for line in Path(args[-1]).read_text(encoding="utf-8").splitlines()]
        block = [r for r in rows if r[0] == "bloco_vu"]
        self.assertEqual(len(block), 1)
        for item in ("instrucoes=10", "posicoes_tabela=3", "entradas=2", "xgkick=1", "mpg=1"):
            self.assertIn(item, block[0][7].split(";"))
        self.assertEqual([r[7] for r in rows if r[0] == "entrada_vu"],
                         ["posicao=0;instrucao=0;destino=6", "posicao=2;instrucao=4;destino=8"])
        local = {(r[2], r[3], r[7]) for r in rows if r[0] == "local"}
        self.assertEqual(local, {
            ("dma2_gif", "FUN_a", "0x1000A000"), ("vu_upload_ref", "FUN_a", "A"),
            ("vif_direct", "FUN_a", "0x50000000"), ("chamada_dma_canal", "FUN_a", "canal=1"),
            ("dma1_vif1", "FUN_b", "0x10009000"), ("vu0_vcallms", "FUN_b", "0x10")})
        summary = {r[4]: r[7] for r in rows if r[0] == "resumo"}
        self.assertIn("funcoes_asm_render=1", summary["game"])
        self.assertIn("funcoes_c=1", summary["sdk"])

    def test_mpg_split_and_branch_wrap(self):
        program = [branch(0, -2 % 2048), NOP] + [(0x01000000, 0x2FF)] * 700
        words = {BASE + 4 * i: w for i, w in enumerate(chain(program))}
        block = gfx_census.vu_blocks(words)[0]
        self.assertEqual((block["instructions"], block["uploads"]), (702, 3))
        self.assertEqual(block["entries"], [(0, 2046)])

    def test_clear_errors(self):
        with tempfile.TemporaryDirectory() as tmp:
            args = sample(Path(tmp))
            (Path(tmp) / "asm/vu.s").write_text(vutext([0x12345678] * 8), encoding="utf-8")
            code, message = run(args)
            self.assertEqual(code, 1)
            self.assertIn("formato diferente", message)
            (Path(tmp) / "asm/vu.s").unlink()
            self.assertIn(".vutext", run(args)[1])
            self.assertFalse(Path(args[-1]).exists())


class DocumentTest(unittest.TestCase):
    """The numbers quoted in the research document are the ones of the committed TSV."""

    @classmethod
    def setUpClass(cls):
        cls.rows = [line.split("\t") for line in
                    (ROOT / "docs/port/gfx_census.tsv").read_text(encoding="utf-8").splitlines()]
        cls.document = (ROOT / "docs/port/GRAPHICS_RESEARCH.md").read_text(encoding="utf-8")

    def table(self, marker):
        body = self.document.split(f"<!-- {marker} -->", 1)[1].strip().split("\n\n", 1)[0]
        return [[c.strip().strip("`") for c in line.strip("|").split("|")] for line in body.splitlines()[2:]]

    def test_vu_blocks(self):
        blocks = {r[2]: (r[1], dict(i.split("=") for i in r[7].split(";"))) for r in self.rows if r[0] == "bloco_vu"}
        table = self.table("tsv:blocos")
        self.assertEqual([row[0] for row in table], sorted(blocks))
        for label, start, instructions, size, entries, xgkick in table:
            address, values = blocks[label]
            self.assertEqual((start, instructions, size, entries, xgkick),
                             (address, values["instrucoes"], values["bytes_codigo"], values["entradas"],
                              values["xgkick"]), label)
        self.assertEqual([blocks[k][1]["instrucoes"] for k in "ABC"], ["77", "1868", "495"])
        self.assertEqual(blocks["B"][1]["entradas"], "32")

    def test_site_counts(self):
        totals = Counter()
        for r in self.rows:
            if r[0] == "total":
                totals[r[2], r[4]] += int(r[7])
        table = self.table("tsv:totais")
        self.assertEqual({row[0] for row in table}, {category for category, _ in totals})
        for category, game, sdk, middleware in table:
            self.assertEqual([int(game), int(sdk), int(middleware)],
                             [totals[category, o] for o in ("game", "sdk", "middleware")], category)

    def test_summary_and_functions(self):
        summary = {r[4]: dict(i.split("=") for i in r[7].split(";")) for r in self.rows if r[0] == "resumo"}
        for origin, count, size, in_c, in_render, render_bytes in self.table("tsv:resumo"):
            v = summary[origin]
            self.assertEqual([count, size, in_c, in_render, render_bytes],
                             [v["funcoes"], v["bytes"], v["funcoes_c"], v["funcoes_asm_render"],
                              v["bytes_asm_render"]], origin)
        known = {r[3] for r in self.rows if r[0] == "local"}
        senders = set(re.findall(r"FUN_[0-9a-f]{8}", self.document.split("## 2.")[0]))
        helpers = {"FUN_0034a540", "FUN_0034a828", "FUN_0034a890", "FUN_00162070"}
        self.assertEqual(senders - known - helpers, set())

    def test_tsv_holds_no_instruction_words(self):
        for r in self.rows[1:]:
            self.assertEqual(len(r), 8)


if __name__ == "__main__":
    unittest.main()
