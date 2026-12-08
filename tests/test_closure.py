import contextlib
import io
import json
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "decomp/tools"))
import closure  # noqa: E402


def func(name, *body):
    lines = [f"nonmatching {name}, 0x10", "", f"glabel {name}"]
    lines += [f"    /* 0 00100000 00000000 */  {line}" for line in body]
    return "\n".join(lines + [f"endlabel {name}", ""])


# main -> a (jal) -> b (tail j); a -> lib (sdk) -> hidden; main refers to a callback
# table (cb) and takes the address of "taken"; "switch" uses a jump table.
TEXT = "".join([
    func("main", "jal        a", "lui        $v0, %hi(D_table)", "addiu      $a0, $a0, %lo(taken)",
         "lw         $v1, %lo(jtbl_1)($at)", ".word 0"),
    func("a", "j          b", " jal       lib", "bnez       $v0, .L1", "j          .L1"),
    func("b", "jr         $ra"),
    func("lib", "jal        hidden"),
    func("hidden", "jr         $ra"),
    func("cb", "jr         $ra"),
    func("taken", "jr         $ra"),
    func("case", "jr         $ra"),
    func("done", "jal        leaf"),
    func("leaf", "jal        done"),
])
DATA = """.section .data
dlabel D_table
    /* 0 003A0000 00000000 */ .word D_inner
enddlabel D_table
dlabel D_inner
    /* 4 003A0004 00000000 */ .word cb
enddlabel D_inner
dlabel jtbl_1
    /* 8 003A0008 00000000 */ .word case
enddlabel jtbl_1
"""
NAMES = ["main", "a", "b", "lib", "hidden", "cb", "taken", "case", "done", "leaf"]
IN_C = ["b", "done", "leaf"]


class ClosureTest(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.repo = Path(tmp.name)
        census = [{"name": n, "start": f"0x{0x100000 + i * 16:08x}", "size": 16 * (i + 1),
                   "origin": "sdk" if n == "lib" else "game"} for i, n in enumerate(NAMES)]
        self.write("docs/census/functions.json", json.dumps({"functions": census}))
        self.write("decomp/src/functions.tsv",
                   "".join(f"{n}\t0x0\t0x10\t{n}.c\n" for n in IN_C))
        self.write("decomp/asm/cod/000000.s", TEXT)
        self.write("decomp/asm/data/cod/data.s", DATA)
        self.write("docs/progress/roots.tsv",
                   "# comment\ngame\tmain\tentry\tsynthetic\nready\tdone\tin C\tsynthetic\n")

    def write(self, relative, text):
        path = self.repo / relative
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8")

    def run_tool(self, *extra):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            self.assertEqual(closure.main(["--repo", str(self.repo), *extra]), 0)
        return out.getvalue()

    def test_graph_edges(self):
        direct, indirect = closure.build_graph(self.repo / "decomp/asm")
        self.assertEqual(direct["main"], {"a"})
        self.assertEqual(direct["a"], {"b", "lib"})
        self.assertEqual(indirect["main"], {"cb", "taken"})  # jump table is internal

    def test_boundary_and_indirect_totals(self):
        result = json.loads(self.run_tool("--json"))["game"]
        # main, a, b, cb, taken; lib is replaced and hidden is never visited.
        self.assertEqual(result["total"]["functions"], 5)
        self.assertEqual(result["total"]["bytes"], 16 + 32 + 48 + 96 + 112)
        self.assertEqual(result["total"]["c_functions"], 1)
        self.assertEqual(result["direct"]["functions"], 3)
        self.assertEqual(result["indirect_only"], {**result["indirect_only"], "functions": 2, "bytes": 208})
        self.assertEqual(result["replaced"], {"functions": 1, "bytes": 64})

    def test_all_c_root_is_100_percent(self):
        result = json.loads(self.run_tool("--json"))["ready"]
        self.assertEqual(result["total"]["pct_functions"], 100.0)
        self.assertEqual(result["total"]["pct_bytes"], 100.0)
        self.assertEqual(result["blockers"], [])

    def test_output_files_and_exclusive_bytes(self):
        self.run_tool()
        progress = self.repo / "docs/progress"
        rows = [line.split("\t") for line in (progress / "blockers.tsv").read_text(encoding="utf-8").splitlines()]
        self.assertEqual(rows[0], ["funcao", "tamanho", "bytes_desbloqueados", "raizes"])
        values = {r[0]: int(r[2]) for r in rows[1:]}
        # b is in C, so a only holds itself; main holds every asm function behind it.
        self.assertEqual(values, {"main": 16 + 32 + 96 + 112, "a": 32, "cb": 96, "taken": 112})
        self.assertEqual(len((progress / "closure.tsv").read_text(encoding="utf-8").splitlines()), 3)
        self.assertIn("todo em C", (progress / "CLOSURE.md").read_text(encoding="utf-8"))

    def test_shared_child_is_not_exclusive(self):
        funcs = {n: {"size": 4, "c": False} for n in "rxyz"}
        edges = {"r": {"x", "y"}, "x": {"z"}, "y": {"z"}, "z": {"r"}}
        self.assertEqual(closure.exclusive_bytes(["r"], set(funcs), funcs, [edges]),
                         {"r": 16, "x": 4, "y": 4, "z": 4})

    def test_single_root_query_writes_nothing(self):
        self.assertIn("a: 1/2", self.run_tool("--root", "a"))
        self.assertFalse((self.repo / "docs/progress/closure.tsv").exists())

    def test_invalid_roots_are_rejected(self):
        for row in ("x\tnope\td\te\n", "x\tlib\td\te\n", "x\tmain\td\n"):
            self.write("docs/progress/roots.tsv", row)
            with self.assertRaises(SystemExit):
                self.run_tool()


if __name__ == "__main__":
    unittest.main()
