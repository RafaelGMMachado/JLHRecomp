#!/usr/bin/env python3
"""Onde estão as ferramentas externas (PS2DEV, compilador SN, venvs). Fonte única.

Raiz das ferramentas, na ordem:
1. variável de ambiente JLH_TOOLS;
2. "tools_root" de local-data/setup.json deste repositório (gravado por `tools/setup.py --tools`);
3. o mesmo arquivo no repositório principal ($ORQ_MAIN_REPO), para worktrees de tarefa;
4. padrão: <unidade do repositório>/Tools/JusticeLeagueHeroes.

`python decomp/tools/tool_paths.py` imprime a raiz (usado pelos scripts PowerShell).
"""
from __future__ import annotations

import json
import os
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
CONFIG_RELATIVE = Path("local-data") / "setup.json"


def read_config(repo: Path = ROOT) -> dict:
    path = repo / CONFIG_RELATIVE
    if not path.is_file():
        return {}
    try:
        data = json.loads(path.read_text(encoding="utf-8-sig"))
    except json.JSONDecodeError as exc:
        raise SystemExit(f"configuração local inválida em {path}: {exc}") from None
    if not isinstance(data, dict):
        raise SystemExit(f"configuração local inválida em {path}: esperado um objeto JSON")
    return data


def setting(key: str, repo: Path = ROOT) -> str | None:
    """Valor de `key` na configuração local deste repositório ou do principal."""
    repos = [repo]
    if os.environ.get("ORQ_MAIN_REPO"):
        repos.append(Path(os.environ["ORQ_MAIN_REPO"]))
    for candidate in repos:
        value = read_config(candidate).get(key)
        if value:
            return str(value)
    return None


def tools_root(repo: Path = ROOT) -> Path:
    value = os.environ.get("JLH_TOOLS") or setting("tools_root", repo)
    if value:
        return Path(value)
    return Path(repo.anchor) / "Tools" / "JusticeLeagueHeroes"


def compilers_dir() -> Path:
    return tools_root() / "compilers"


def gas_path() -> Path:
    return tools_root() / "ps2dev" / "ee" / "bin" / "mips64r5900el-ps2-elf-as.exe"


def runtime_dir() -> Path:
    return tools_root() / "runtime32"


if __name__ == "__main__":
    print(tools_root())
