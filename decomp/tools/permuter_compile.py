"""Compilador do permuter: `permuter_compile.py ENTRADA.c -o SAIDA.o`.

Mesmo caminho do `decomp/tools/probe_compile.py` (e do build relocável) com a toolchain fixada:
SN ee-gcc 2.95.3-136 `cc1` (probe_compile.PINNED_FLAGS) -> regra de laço curto `loop6` -> SN ps2eeas 1.8.19.
O decomp-permuter chama `bash compile.sh <c> -o <o>`; o `compile.sh` gerado por `decomp/tools/permute.py`
só repassa os argumentos para este script. Código de saída 0 só se o objeto foi gerado.
"""
from __future__ import annotations

import argparse
import importlib.util
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import tool_paths  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
_spec = importlib.util.spec_from_file_location("probe_compile", ROOT / "decomp/tools/probe_compile.py")
probe = importlib.util.module_from_spec(_spec)
assert _spec and _spec.loader
sys.modules[_spec.name] = probe
_spec.loader.exec_module(probe)

DEFAULT_COMPILERS = tool_paths.compilers_dir()


def pinned_candidate(compilers: Path) -> dict:
    cand = next((c for c in probe.candidates(compilers, [probe.PINNED_COMPILER])
                 if c["id"] == probe.PINNED_COMPILER), None)
    if cand is None:
        raise SystemExit(f"toolchain fixada {probe.PINNED_COMPILER} não encontrada em {compilers}")
    return cand


def compile_object(source: Path, output: Path, compilers: Path = DEFAULT_COMPILERS,
                   flags: str = probe.PINNED_FLAGS) -> tuple[bool, str]:
    cand = pinned_candidate(compilers)
    asm = output.with_name(output.name + ".s")
    ok, err = probe.compile_s(cand, source, flags, asm, "-S")
    if ok:
        asm.write_text(probe.pad_short_loops(asm.read_text(encoding="utf-8", errors="replace"),
                                             probe.SHORT_LOOP_MIN), encoding="utf-8")
        ok, err = probe.sn_assemble(cand["assembler"], asm, output)
    try:
        asm.unlink()
    except OSError:
        pass
    return ok, err


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("source", type=Path)
    ap.add_argument("-o", dest="output", type=Path, required=True)
    ap.add_argument("--compilers", type=Path, default=DEFAULT_COMPILERS)
    ap.add_argument("--flags", default=probe.PINNED_FLAGS, help="padrão: " + probe.PINNED_FLAGS)
    a = ap.parse_args(argv)
    ok, err = compile_object(a.source, a.output, a.compilers, a.flags)
    if not ok:
        print(err, file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
