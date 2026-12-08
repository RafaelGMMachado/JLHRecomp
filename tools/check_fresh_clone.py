#!/usr/bin/env python3
"""Prova de clone limpo: clona, roda `setup.py --elf <referência>` e o build relocável, confere o SHA-256.

    python tools/check_fresh_clone.py --elf <SLUS_213.04>              # clona o HEAD
    python tools/check_fresh_clone.py --elf <SLUS_213.04> --worktree   # o que um commit desta árvore conteria

O clone não vê local-data/, ORQ_MAIN_REPO nem o cache de objetos C: só recebe a referência e a
raiz das ferramentas (JLH_TOOLS). `--worktree` não toca no índice nem no histórico deste
repositório: copia os arquivos para um repositório temporário e clona esse.
"""
from __future__ import annotations

import argparse
import hashlib
import os
import shutil
import stat
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "decomp" / "tools"))

import tool_paths  # noqa: E402

EXPECTED_SHA256 = "9f21fe99c96ddad20316b125541baca8b9094a2234b0adf22bc0d8c4b0ba6337"


def git(root: Path, *args: str) -> str:
    return subprocess.run(["git", *args], cwd=root, check=True, capture_output=True, text=True,
                          encoding="utf-8").stdout


def listed(root: Path, *args: str) -> set[str]:
    return {name for name in git(root, "ls-files", "-z", *args).split("\0") if name}


def snapshot_files(root: Path) -> list[str]:
    """Arquivos que um commit limpo da árvore atual teria: os não ignorados que existem no disco.

    Um arquivo ainda no índice mas coberto pelo .gitignore (asm gerado) fica de fora.
    """
    candidates = listed(root, "--cached", "--others", "--exclude-standard")
    ignored = listed(root, "--cached", "--ignored", "--exclude-standard")
    return sorted(name for name in candidates - ignored if (root / name).is_file())


def snapshot_repository(root: Path, destination: Path) -> None:
    for name in snapshot_files(root):
        target = destination / name
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(root / name, target)
    git(destination, "init", "--quiet")
    git(destination, "add", "--all")
    git(destination, "-c", "user.name=snapshot", "-c", "user.email=snapshot@localhost", "-c", "commit.gpgsign=false",
        "commit", "--quiet", "--no-verify", "-m", "snapshot")


def remove_tree(path: Path) -> None:
    def writable(function, name, _info):
        os.chmod(name, stat.S_IWRITE)
        function(name)

    shutil.rmtree(path, onerror=writable)


def run(command: list[str], cwd: Path, env: dict) -> None:
    print("$ " + " ".join(command), flush=True)
    if subprocess.run(command, cwd=cwd, env=env).returncode:
        raise SystemExit(f"FALHOU: {' '.join(command)}")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--elf", type=Path, required=True, help="seu SLUS_213.04 (só leitura)")
    ap.add_argument("--worktree", action="store_true", help="prova a árvore de trabalho em vez do HEAD")
    ap.add_argument("--keep", action="store_true", help="não apaga a pasta temporária")
    a = ap.parse_args()

    elf = a.elf.resolve()
    base = Path(tempfile.mkdtemp(prefix="jlh-clone-"))
    try:
        source = ROOT
        if a.worktree:
            source = base / "snapshot"
            source.mkdir()
            snapshot_repository(ROOT, source)
        clone = base / "clone"
        git(base, "clone", "--quiet", "--no-hardlinks", str(source), str(clone))
        tracked_asm = [name for name in listed(clone) if name.startswith("decomp/asm/") and name.endswith(".s")]
        if tracked_asm:
            raise SystemExit(f"FALHOU: o clone ainda tem asm versionado ({len(tracked_asm)} arquivos)")

        env = {key: value for key, value in os.environ.items() if key not in ("ORQ_MAIN_REPO", "JLH_C_CACHE")}
        env["JLH_TOOLS"] = str(tool_paths.tools_root())
        splat = tool_paths.setting("splat_python")
        if splat:
            env.setdefault("JLH_SPLAT_PYTHON", splat)

        run([sys.executable, "tools/audit_rom_firewall.py"], clone, env)
        run([sys.executable, "tools/setup.py", "--elf", str(elf)], clone, env)
        run([sys.executable, "tools/setup.py", "--check"], clone, env)
        output = clone / "local-data" / "build" / "fresh"
        run(["powershell", "-NoProfile", "-ExecutionPolicy", "Bypass", "-File",
             "decomp/tools/build_relocatable.ps1", "-OutDir", str(output)], clone, env)
        found = hashlib.sha256((output / "SLUS_213.04").read_bytes()).hexdigest()
        print(f"SHA-256 do clone limpo: {found}")
        if found != EXPECTED_SHA256:
            print(f"FALHOU: esperado {EXPECTED_SHA256}")
            return 1
        print("CLONE LIMPO APROVADO")
        return 0
    finally:
        if a.keep:
            print(f"pasta mantida: {base}")
        else:
            remove_tree(base)


if __name__ == "__main__":
    raise SystemExit(main())
