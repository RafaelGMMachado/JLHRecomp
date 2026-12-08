"""Prepara (e opcionalmente roda) o decomp-permuter para uma função do SLUS_213.04 no Windows.

    python decomp/tools/permute.py FUN_xxxxxxxx [--start-source arq.c] [--run] [--minutes 30]

Cria `local-data/build/permuter/<função>/` (fora do git) com o layout que o decomp-permuter espera:
  base.c         ponto de partida (--start-source; padrão decomp/src/<função>.c ou decomp/toolchain/permuter/<função>/initial.c)
  target.o       o asm do splat da função (decomp/asm/cod/000000.s) montado pelo GAS do PS2DEV; antes de
                 usá-lo, os bytes são comparados com o ELF de referência (campos de relocação mascarados)
  compile.sh     `bash compile.sh <c> -o <o>` -> `decomp/tools/permuter_compile.py`, o mesmo caminho do
                 probe_compile.py: cc1 2.95.3-136 (probe_compile.PINNED_FLAGS) -> loop6 -> ps2eeas 1.8.19
  settings.toml  func_name, compiler_type = "gcc" e o objdump do PS2DEV (sem `-m mips:4300`, que
                 decodificaria errado `lq`/`sq` do R5900)

Com --run, executa `permuter.py <dir> --stop-on-zero` com o Python do permuter-venv, com PATH ajustado
(bash do Git for Windows, `cpp.exe` do próprio pacote 2.95.3-136 para o pré-processamento do permuter,
binutils do PS2DEV e as DLLs MINGW32 delas). O tempo é limitado por --minutes; a saída (com o nome da
função, pontuação inicial, iterações e tempo) vai para `permuter.log` no diretório de trabalho, e a melhor
fonte encontrada é copiada para `found.c` (só é "casada" se a pontuação final for 0; confirme com
`decomp/tools/probe_compile.py`). O decomp-permuter não é modificado.
"""
from __future__ import annotations

import argparse
import os
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "decomp" / "tools"))
import permuter_compile  # noqa: E402  (carrega também o probe_compile)
import tool_paths  # noqa: E402

probe = permuter_compile.probe
TOOLS = tool_paths.tools_root()
DEFAULTS = {
    "permuter": TOOLS / "decomp-permuter",
    "venv_python": TOOLS / "permuter-venv/Scripts/python.exe",
    "ps2dev_bin": TOOLS / "ps2dev/ee/bin",
    "runtime": TOOLS / "runtime32",
    "compilers": TOOLS / "compilers",
}
ANSI = re.compile(r"\x1b\[[0-9;]*m")
GIT_BASH_DIRS =[Path("C:/Program Files/Git/usr/bin"), Path("C:/Program Files/Git/bin")]


def function_block(asm: Path, name: str) -> tuple[int, int, list[str]]:
    text = asm.read_text(encoding="utf-8", errors="replace")
    m = re.search(rf"^nonmatching\s+{re.escape(name)}\s*,\s*(0x[0-9A-Fa-f]+|\d+)\s*$(.*?)^endlabel\s+{re.escape(name)}\s*$",
                  text, re.M | re.S)
    if not m:
        raise SystemExit(f"função {name} ausente em {asm}")
    size = int(m.group(1), 0)
    body = m.group(2).splitlines()
    first = next((re.search(r"/\*\s*[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s", ln) for ln in body
                  if re.search(r"/\*\s*[0-9A-Fa-f]+\s+[0-9A-Fa-f]{8}\s", ln)), None)
    if first is None:
        raise SystemExit(f"{name}: nenhuma instrução no bloco")
    if "jtbl_" in m.group(0):
        raise SystemExit(f"{name} usa tabela de saltos (jtbl_); o permuter não é preparado para isso")
    return int(first.group(1), 16), size, body + [f"endlabel {name}"]


def target_source(name: str, body: list[str]) -> str:
    lines = ['.include "macro.inc"', ".set noat", ".set noreorder", '.section .text, "ax"', ""]
    for ln in body:
        ln = re.sub(r"/\*.*?\*/", "", ln).rstrip()
        if ln.strip():
            lines.append(ln)
    return "\n".join(lines) + "\n"


def tool_env(paths: dict) -> dict:
    env = dict(os.environ)
    cpp_dir = next((p.parent for p in (paths["compilers"] / "ee-gcc2.95.3-136").rglob("cpp.exe")), None)
    if cpp_dir is None:
        raise SystemExit("cpp.exe do ee-gcc 2.95.3-136 não encontrado (o permuter pré-processa com `cpp`)")
    extra = [str(d) for d in GIT_BASH_DIRS if (d / "bash.exe").is_file()]
    extra += [str(cpp_dir), str(paths["ps2dev_bin"]), str(paths["runtime"])]
    env["PATH"] = os.pathsep.join(extra + [env.get("PATH", "")])
    return env


def build_target(work: Path, name: str, start: int, size: int, body: list[str], paths: dict,
                 elf: Path | None) -> str:
    s = work / "target.s"
    s.write_text(target_source(name, body), encoding="utf-8")
    o = work / "target.o"
    p = subprocess.run([str(paths["ps2dev_bin"] / "mips64r5900el-ps2-elf-as.exe"), "-march=r5900", "-mabi=eabi",
                        "-EL", "-I", str(ROOT / "decomp/include"), "-o", str(o), str(s)],
                       capture_output=True, text=True, env=tool_env(paths))
    if p.returncode != 0:
        raise SystemExit(f"montagem do alvo falhou: {(p.stderr or p.stdout).strip()[-1500:]}")
    body_bytes, relocs, _real, _syms = probe.object_function(o, name)
    if len(body_bytes) != size:
        raise SystemExit(f"target.o tem {len(body_bytes)} bytes; esperado 0x{size:x}")
    if elf is None:
        return "alvo montado (sem --elf: não comparado com a referência)"
    cmp = probe.compare(probe.reference_bytes(elf, start, start + size), body_bytes, relocs)
    if not cmp["match"]:
        raise SystemExit(f"target.o difere da referência: {cmp['first']}")
    return f"alvo confere com a referência ({cmp['ref_words']} palavras)"


def write_base(start_source: Path, base: Path, compilers: Path) -> None:
    """base.c é a própria fonte; com `#include "..."` (ex.: common.h) ela é pré-processada, porque o
    caminho relativo não vale no diretório do permuter."""
    if not re.search(rb'(?m)^\s*#\s*include\s*"', start_source.read_bytes()):
        shutil.copyfile(start_source, base)
        return
    cand = permuter_compile.pinned_candidate(compilers)
    ok, err = probe.compile_s(cand, start_source.resolve(), "-P -DPERMUTER", base, "-E")
    if not ok:
        raise SystemExit(f"pré-processamento de {start_source} falhou: {err}")


def prepare(name: str, start_source: Path, work: Path, asm: Path, elf: Path | None, paths: dict) -> dict:
    start, size, body = function_block(asm, name)
    if work.exists():
        shutil.rmtree(work)
    work.mkdir(parents=True)
    write_base(start_source, work / "base.c", paths["compilers"])
    note = build_target(work, name, start, size, body, paths, elf)
    compiler = (ROOT / "decomp/tools/permuter_compile.py").as_posix()
    python = Path(sys.executable).as_posix()
    flags = probe.flags_for(name)
    (work / "compile.sh").write_text(
        "#!/usr/bin/env bash\n"
        f"# Gerado por decomp/tools/permute.py: cc1 2.95.3-136 {flags} -> loop6 -> ps2eeas 1.8.19\n"
        f'exec "{python}" "{compiler}" "$1" -o "$3" --compilers "{paths["compilers"].as_posix()}" --flags="{flags}"\n',
        encoding="utf-8", newline="\n")
    objdump = (paths["ps2dev_bin"] / "mips64r5900el-ps2-elf-objdump.exe").as_posix()
    (work / "settings.toml").write_text(
        f'func_name = "{name}"\ncompiler_type = "gcc"\nobjdump_command = "{objdump} -drz"\n', encoding="utf-8")
    return {"start": start, "size": size, "note": note}


def best_output(work: Path) -> tuple[int, Path] | None:
    best = None
    for d in work.glob("output-*-*"):
        m = re.fullmatch(r"output-(\d+)-(\d+)", d.name)
        if m and (d / "source.c").is_file():
            key = (int(m.group(1)), int(m.group(2)))
            if best is None or key < best[0]:
                best = (key, d)
    return (best[0][0], best[1] / "source.c") if best else None


def portable(text: str) -> str:
    """Troca caminhos desta máquina por marcadores: o log é versionado como prova."""
    for root, label in ((ROOT, "<repo>"), (TOOLS, "<tools>")):
        for form in (str(root), root.as_posix()):
            text = text.replace(form, label)
    return text


def run(name: str, work: Path, paths: dict, minutes: float, extra: list[str], info: dict) -> int:
    log = work / "permuter.log"
    cmd = [str(paths["venv_python"]), "-u", str(paths["permuter"] / "permuter.py"), str(work), "--stop-on-zero",
           *extra]
    t0 = time.time()
    status = "terminou"
    with log.open("w", encoding="utf-8", newline="\n") as fh:
        fh.write(f"# função {name} 0x{info['start']:08x}..0x{info['start'] + info['size']:08x}\n")
        fh.write(portable(f"# {info['note']}\n# comando: {' '.join(cmd)}\n# limite: {minutes} min\n"))
        fh.flush()
        proc = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=tool_env(paths),
                                cwd=str(work), text=True, encoding="utf-8", errors="replace")
        last_status = ""
        try:
            assert proc.stdout is not None
            buf = ""
            while True:
                ch = proc.stdout.read(1)
                if not ch:
                    break
                if ch in "\r\n":
                    buf = ANSI.sub("", buf)
                    if buf.startswith("iteration "):
                        last_status = buf  # linha de progresso (reescrita com \r): só a última vai ao log
                    elif buf.strip():
                        fh.write(portable(buf) + "\n")
                        fh.flush()
                        print(buf, flush=True)
                    buf = ""
                else:
                    buf += ch
                if time.time() - t0 > minutes * 60:
                    status = "limite de tempo"
                    proc.kill()
                    break
        finally:
            if proc.poll() is None:
                proc.kill()
            proc.wait()
        elapsed = time.time() - t0
        best = best_output(work)
        if last_status:
            fh.write(last_status + "\n")
        fh.write(f"# {status}: {elapsed:.1f} s; código {proc.returncode}\n")
        if best:
            shutil.copyfile(best[1], work / "found.c")
            fh.write(f"# melhor pontuação encontrada: {best[0]} ({best[1].parent.name}) -> found.c\n")
        else:
            fh.write("# nenhuma melhora sobre base.c\n")
    print(f"{status} em {elapsed:.1f} s; {last_status}")
    print(f"log: {log}")
    if best:
        print(f"melhor pontuação {best[0]} -> {work / 'found.c'}")
    return 0 if best and best[0] == 0 else 1


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("function")
    ap.add_argument("--start-source", type=Path)
    ap.add_argument("--asm", type=Path, default=ROOT / "decomp/asm/cod/000000.s")
    ap.add_argument("--elf", type=Path, help="ELF de referência para conferir target.o (recomendado)")
    ap.add_argument("--workdir", type=Path, help="padrão: local-data/build/permuter/<função>")
    ap.add_argument("--run", action="store_true", help="roda o permuter depois de preparar")
    ap.add_argument("--minutes", type=float, default=30.0, help="limite de tempo da execução (padrão 30)")
    ap.add_argument("--permuter-arg", action="append", default=[], help="argumento extra para permuter.py")
    for k, v in DEFAULTS.items():
        ap.add_argument(f"--{k.replace('_', '-')}", type=Path, default=v)
    a = ap.parse_args(argv)
    paths = {k: getattr(a, k) for k in DEFAULTS}
    src = a.start_source
    if src is None:
        for cand in (ROOT / "decomp/src" / f"{a.function}.c", ROOT / "decomp/toolchain/permuter" / a.function / "initial.c"):
            if cand.is_file():
                src = cand
                break
    if src is None or not src.is_file():
        raise SystemExit("informe --start-source (nenhum decomp/src/<função>.c nem decomp/toolchain/permuter/<função>/initial.c)")
    work = (a.workdir or ROOT / "local-data/build/permuter" / a.function).resolve()
    info = prepare(a.function, src, work, a.asm, a.elf, paths)
    print(f"{a.function}: 0x{info['start']:08x}+0x{info['size']:x}; {info['note']}")
    print(f"diretório: {work}")
    if not a.run:
        return 0
    return run(a.function, work, paths, a.minutes, a.permuter_arg, info)


if __name__ == "__main__":
    raise SystemExit(main())
