#!/usr/bin/env python3
"""Preparação única: da SUA cópia do jogo até todo o asm que o build usa.

    python tools/setup.py --iso <ISO USA SLUS-21304>     (ou --elf <SLUS_213.04>)
    python tools/setup.py            # de novo: usa o que foi guardado; não refaz o que está em dia
    python tools/setup.py --check    # só confere; não escreve nada

Confere o SHA-256 da ISO/ELF, grava o ELF em local-data/target/, guarda os caminhos escolhidos em
local-data/setup.json (ignorados pelo git) e gera decomp/asm/**/*.s. Nenhum arquivo versionado é
alterado. Só usa a biblioteca padrão; o splat roda num Python próprio (ver docs/SETUP.md).
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "decomp" / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "asset-extractor"))

import extract_boot_elf  # noqa: E402
import generate_vutext_hasm  # noqa: E402
import rebuild_elf_container  # noqa: E402
import splat_postprocess  # noqa: E402
import tool_paths  # noqa: E402

EXPECTED_ISO_SHA256 = extract_boot_elf.EXPECTED_ISO_SHA256
EXPECTED_ELF_SHA256 = rebuild_elf_container.EXPECTED_REFERENCE_SHA256
SPLAT_PINS = {"splat64": "0.50.1", "spimdisasm": "1.43.0", "rabbitizer": "1.16.2"}
TARGET = Path("local-data/target/SLUS_213.04")
MANIFEST = Path("local-data/build/setup/manifest.json")

DATA_FILES = ("003FA880.sbss.s", "003FC300.bss.s", "2A4D00.data.s", "2C8200.rodata.s",
              "2F6C80.gcc_except_table.s", "2F6D00.sdata.s")
TEXT_OUTPUT = "decomp/asm/cod/000000.s"
VU_OUTPUT = "decomp/asm/cod/29FFE0.s"
CONTAINER_OUTPUT = "decomp/asm/ee/elf_container.s"
OUTPUTS = (TEXT_OUTPUT, VU_OUTPUT, *(f"decomp/asm/data/cod/{name}" for name in DATA_FILES), CONTAINER_OUTPUT)
# Tudo o que muda o resultado da geração, além do ELF (que é fixo por SHA-256).
INPUTS = (
    "decomp/config/slus_213.04.yaml",
    "decomp/config/symbol_addrs.txt",
    "decomp/config/function_starts.txt",
    "decomp/config/text_word_ranges.txt",
    "decomp/config/vutext_references.txt",
    "decomp/tools/requirements-splat.txt",
    "decomp/tools/run_splat.py",
    "decomp/tools/splat_postprocess.py",
    "decomp/tools/generate_vutext_hasm.py",
    "decomp/tools/rebuild_elf_container.py",
    "tools/setup.py",
)


class SetupError(Exception):
    pass


def sha256_file(path: Path) -> str:
    return extract_boot_elf.hash_file(path)


def sha256_text(path: Path) -> str:
    """SHA-256 independente do fim de linha escolhido pelo checkout do git."""
    return hashlib.sha256(path.read_bytes().replace(b"\r\n", b"\n")).hexdigest()


def write_atomic(path: Path, data: bytes) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    temporary = path.with_name(f".{path.name}.{os.getpid()}.tmp")
    temporary.write_bytes(data)
    os.replace(temporary, path)


# ----------------------------------------------------------------- origem (ISO / ELF)
def elf_from_iso(iso: Path) -> bytes:
    if not iso.is_file():
        raise SetupError(f"ISO não encontrada: {iso}")
    print(f"Conferindo SHA-256 da ISO: {iso}")
    found = sha256_file(iso)
    if found != EXPECTED_ISO_SHA256:
        raise SetupError(
            "SHA-256 da ISO não confere (região/versão errada ou imagem alterada).\n"
            f"  encontrado: {found}\n  esperado:   {EXPECTED_ISO_SHA256}\n"
            "O projeto só reconstrói a versão USA SLUS-21304 (docs/TARGET_IDENTITY.md).")
    return check_elf(extract_boot_elf.read_boot_elf(iso)[2], f"ELF de boot de {iso}")


def check_elf(data: bytes, origin: str) -> bytes:
    found = hashlib.sha256(data).hexdigest()
    if found != EXPECTED_ELF_SHA256:
        raise SetupError(
            f"SHA-256 não confere em {origin} (região/versão errada ou arquivo alterado).\n"
            f"  encontrado: {found}\n  esperado:   {EXPECTED_ELF_SHA256}\n"
            "O projeto só reconstrói o SLUS_213.04 da versão USA SLUS-21304 (docs/TARGET_IDENTITY.md).")
    return data


def elf_from_file(path: Path) -> bytes:
    if not path.is_file():
        raise SetupError(f"ELF não encontrado: {path}")
    return check_elf(path.read_bytes(), str(path))


def find_elf(root: Path, iso: Path | None, elf: Path | None) -> bytes:
    """Bytes conferidos do SLUS_213.04: argumento, cópia local, configuração ou repositório principal."""
    if iso is not None:
        return elf_from_iso(iso)
    if elf is not None:
        return elf_from_file(elf)
    if (root / TARGET).is_file():
        return elf_from_file(root / TARGET)
    saved_elf = tool_paths.setting("elf", root)
    if saved_elf:
        return elf_from_file(Path(saved_elf))
    saved_iso = tool_paths.setting("iso", root)
    if saved_iso:
        return elf_from_iso(Path(saved_iso))
    main_repo = os.environ.get("ORQ_MAIN_REPO")
    if main_repo and (Path(main_repo) / TARGET).is_file():
        return elf_from_file(Path(main_repo) / TARGET)
    raise SetupError("nenhuma cópia do jogo configurada. Rode: python tools/setup.py --iso <caminho da ISO> "
                     "(ou --elf <SLUS_213.04>)")


def save_config(root: Path, values: dict[str, str]) -> None:
    if not values:
        return
    config = tool_paths.read_config(root)
    config.update(values)
    write_atomic(root / tool_paths.CONFIG_RELATIVE, (json.dumps(config, indent=2) + "\n").encode("utf-8"))


# ----------------------------------------------------------------- estado do asm gerado
def input_key(root: Path) -> str:
    digest = hashlib.sha256(EXPECTED_ELF_SHA256.encode())
    for name in INPUTS:
        path = root / name
        digest.update(f"\0{name}\0{sha256_text(path) if path.is_file() else '-'}".encode())
    return digest.hexdigest()


def asm_state(root: Path) -> dict:
    """{"missing": [...], "modified": [...], "stale": bool} do asm gerado em relação ao manifesto."""
    manifest = {}
    if (root / MANIFEST).is_file():
        try:
            manifest = json.loads((root / MANIFEST).read_text(encoding="utf-8"))
        except json.JSONDecodeError:
            manifest = {}
    recorded = manifest.get("outputs", {})
    missing = [name for name in OUTPUTS if not (root / name).is_file()]
    modified = [name for name in OUTPUTS
                if name not in missing and sha256_text(root / name) != recorded.get(name)]
    return {"missing": missing, "modified": modified, "stale": manifest.get("key") != input_key(root)}


def up_to_date(state: dict) -> bool:
    return not (state["missing"] or state["modified"] or state["stale"])


# ----------------------------------------------------------------- geração
def splat_python(root: Path, explicit: str | None) -> str:
    chosen = explicit or os.environ.get("JLH_SPLAT_PYTHON") or tool_paths.setting("splat_python", root)
    if not chosen:
        venv = tool_paths.tools_root(root) / "splat-venv"
        chosen = next((str(p) for p in (venv / "Scripts/python.exe", venv / "bin/python") if p.is_file()),
                      sys.executable)
    probe = ("import importlib.metadata as m, json\n"
             f"print(json.dumps({{n: m.version(n) for n in {sorted(SPLAT_PINS)!r}}}))")
    try:
        result = subprocess.run([chosen, "-I", "-c", probe], capture_output=True, text=True)
    except OSError as exc:
        raise SetupError(f"não foi possível executar o Python do splat ({chosen}): {exc}") from None
    found = json.loads(result.stdout) if result.returncode == 0 else {}
    if found != SPLAT_PINS:
        raise SetupError(
            f"splat nas versões fixadas não encontrado em {chosen} (encontrado: {found or 'nada'}).\n"
            "Crie um venv e instale decomp/tools/requirements-splat.txt; indique-o com --splat-python "
            "ou JLH_SPLAT_PYTHON (docs/SETUP.md).")
    return chosen


def generate(root: Path, elf: bytes, python: str) -> None:
    key = input_key(root)
    work = root / "local-data" / "build" / "setup" / f"work-{os.getpid()}"
    shutil.rmtree(work, ignore_errors=True)
    # Espelha decomp/config para que os caminhos relativos do yaml caiam dentro da área de trabalho.
    config = work / "decomp" / "config"
    splat_input = work / "local-data" / "build" / "splat"
    config.mkdir(parents=True)
    splat_input.mkdir(parents=True)
    offset, size = rebuild_elf_container.load_segment_bounds(elf)
    (splat_input / "SLUS_213.04.rom").write_bytes(elf[offset : offset + size])
    (splat_input / "SLUS_213.04.elf").write_bytes(elf)
    shutil.copyfile(root / "decomp/config/slus_213.04.yaml", config / "slus_213.04.yaml")
    starts = splat_postprocess.load_addresses(root / "decomp/config/function_starts.txt")
    symbols = (root / "decomp/config/symbol_addrs.txt").read_text(encoding="utf-8").rstrip("\n")
    (config / "symbol_addrs.txt").write_text(symbols + "\n" + splat_postprocess.symbol_hints(starts),
                                             encoding="utf-8", newline="\n")

    print("Rodando o splat (cerca de 1 minuto)...", flush=True)
    result = subprocess.run([python, str(root / "decomp/tools/run_splat.py"), "split", "slus_213.04.yaml"],
                            cwd=config, capture_output=True, text=True, encoding="utf-8", errors="replace",
                            env={**os.environ, "PYTHONUTF8": "1"})
    if result.returncode:
        raise SetupError(f"splat falhou ({result.returncode}):\n{(result.stdout + result.stderr)[-4000:]}")

    asm = work / "decomp" / "asm"
    outputs: dict[str, str] = {}
    ranges = splat_postprocess.load_ranges(root / "decomp/config/text_word_ranges.txt")
    outputs[TEXT_OUTPUT] = splat_postprocess.text_words(
        (asm / "cod/000000.s").read_text(encoding="utf-8"), ranges)
    for name in DATA_FILES:
        outputs[f"decomp/asm/data/cod/{name}"] = splat_postprocess.keep_data_literals(
            (asm / "data/cod" / name).read_text(encoding="utf-8"), starts)
    outputs[VU_OUTPUT] = generate_vutext_hasm.render(elf)
    outputs[CONTAINER_OUTPUT] = rebuild_elf_container.generate_source(elf)

    digests = {}
    for name in OUTPUTS:
        data = outputs[name].encode("utf-8")
        write_atomic(root / name, data)
        digests[name] = hashlib.sha256(data).hexdigest()
    write_atomic(root / MANIFEST, (json.dumps({"key": key, "outputs": digests}, indent=2) + "\n").encode())
    shutil.rmtree(work, ignore_errors=True)
    print(f"Asm gerado: {len(OUTPUTS)} arquivos em decomp/asm/.")


def warn_missing_tools(root: Path) -> None:
    tools = tool_paths.tools_root(root)
    needed = {
        "PS2DEV (assembler EE)": tools / "ps2dev/ee/bin/mips64r5900el-ps2-elf-as.exe",
        "runtime MINGW32": tools / "runtime32",
        "compilador SN ee-gcc 2.95.3-136": tools / "compilers/ee-gcc2.95.3-136/bin/ee-gcc.exe",
    }
    for label, path in needed.items():
        if not path.exists() and not (label.startswith("compilador")
                                      and (tools / "compilers/ps2_compilers/ee-gcc2.95.3-136/bin/ee-gcc.exe").exists()):
            print(f"Aviso: {label} não encontrado em {path}; o build vai precisar dele (docs/SETUP.md).")


def run(args: argparse.Namespace, root: Path = ROOT) -> int:
    if args.check:
        find_elf(root, args.iso, args.elf)
        state = asm_state(root)
        if up_to_date(state):
            print("Em dia: ELF conferido e asm gerado igual ao registrado.")
            return 0
        for label, names in (("ausente", state["missing"]), ("diferente", state["modified"])):
            for name in names:
                print(f"{label}: {name}")
        if state["stale"]:
            print("as entradas da geração (configs/scripts) mudaram ou nunca foi gerado")
        print("Desatualizado: rode python tools/setup.py")
        return 1

    chosen = {}
    for key, value in (("iso", args.iso), ("elf", args.elf), ("tools_root", args.tools),
                       ("splat_python", args.splat_python)):
        if value:
            chosen[key] = os.path.abspath(value)

    state = asm_state(root)
    if args.ensure and not args.force and not state["missing"] and not state["stale"]:
        # Chamado pelo build: não sobrescreve um asm editado à mão para um experimento.
        for name in state["modified"]:
            print(f"Aviso: {name} difere do gerado; usando o arquivo como está (python tools/setup.py restaura).")
        return 0

    fresh = up_to_date(state) and not args.force
    # Sem origem explícita e com tudo em dia não há o que extrair nem reler.
    if not fresh or args.iso or args.elf or not (root / TARGET).is_file():
        elf = find_elf(root, args.iso, args.elf)
        target = root / TARGET
        if target.is_file():
            if sha256_file(target) != EXPECTED_ELF_SHA256:
                raise SetupError(f"{target} existe e não é o alvo; apague-o e rode de novo.")
        else:
            write_atomic(target, elf)
            print(f"ELF gravado em {TARGET.as_posix()} (fora do git).")
    save_config(root, chosen)
    if fresh:
        print("Asm já em dia.")
    else:
        elf = elf_from_file(root / TARGET)
        generate(root, elf, splat_python(root, args.splat_python))
    if not args.ensure:
        warn_missing_tools(root)
    return 0


def parser() -> argparse.ArgumentParser:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    source = ap.add_mutually_exclusive_group()
    source.add_argument("--iso", type=Path, help="sua ISO do jogo (USA, SLUS-21304)")
    source.add_argument("--elf", type=Path, help="o SLUS_213.04 já extraído da sua cópia")
    ap.add_argument("--tools", type=Path, help="raiz das ferramentas (guardada em local-data/setup.json)")
    ap.add_argument("--splat-python", help="python.exe do venv com o splat (guardado em local-data/setup.json)")
    mode = ap.add_mutually_exclusive_group()
    mode.add_argument("--check", action="store_true", help="só confere; não escreve nada")
    mode.add_argument("--ensure", action="store_true",
                      help="usado pelos scripts de build: gera só se faltar arquivo ou as entradas mudarem")
    ap.add_argument("--force", action="store_true", help="gera de novo mesmo em dia")
    return ap


def main(argv: list[str] | None = None) -> int:
    args = parser().parse_args(argv)
    if args.tools:
        os.environ["JLH_TOOLS"] = os.path.abspath(args.tools)
    try:
        return run(args)
    except (SetupError, OSError, ValueError) as exc:
        print(f"Preparação falhou: {exc}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    for stream in (sys.stdout, sys.stderr):
        stream.reconfigure(errors="replace")
    raise SystemExit(main())
