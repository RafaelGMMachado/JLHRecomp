#!/usr/bin/env python3
"""Static census of the graphics path (VU microcode, VIF, GIF and DMA).

Reads the splat assembly, the function census and the closure metric files and
writes a TSV that holds only addresses, names and counts: no game bytes. Nothing
here takes part in the build.
"""
from __future__ import annotations

import argparse
import bisect
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

# VU lower instructions (public VU instruction encoding, e.g. ps2tek).
VU_B = 0x20  # bits 25-31 of the lower word
XGKICK_MASK, XGKICK = 0xFE0007FF, 0x800006FC
LOWER_NOP = 0x8000033C
UPPER_I_BIT = 0x80000000  # the lower word is then a float immediate, not code

VIF_MPG = 0x4A
# VIF codes without operand words that may appear around MPG in a code upload chain.
VIF_NO_OPERAND = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x10, 0x11, 0x13, 0x14, 0x15, 0x17}
DMA_CNT, DMA_END = 1, 7

# DMA helpers of the SDK range. Roles read from their code (docs/port/GRAPHICS_RESEARCH.md):
# channel lookup by index, source chain send and normal send.
DMA_CALLS = {"FUN_0034a540": "chamada_dma_canal", "FUN_0034a828": "chamada_dma_cadeia",
             "FUN_0034a890": "chamada_dma_normal"}
CHANNEL_ARG = re.compile(r"\$a0,\s*\$zero,\s*(0x[0-9A-Fa-f]+|\d+)\s*$")

# Constants loaded by `lui`; the high half selects the category. The VIF ones are
# heuristic: a float or a mask with the same high half is counted too.
VIF_LUI = {0x4A00: "vif_mpg", 0x5000: "vif_direct", 0x5100: "vif_directhl",
           0x1400: "vif_mscal", 0x1500: "vif_mscalf", 0x1700: "vif_mscnt"}
MMIO = [(0x10003000, 0x10003800, "reg_gif"), (0x10003800, 0x10003C00, "reg_vif0"),
        (0x10003C00, 0x10004000, "reg_vif1"), (0x10005000, 0x10006000, "fifo_vif"),
        (0x10006000, 0x10007000, "fifo_gif"), (0x10008000, 0x10009000, "dma0_vif0"),
        (0x10009000, 0x1000A000, "dma1_vif1"), (0x1000A000, 0x1000B000, "dma2_gif"),
        (0x12000000, 0x12002000, "reg_gs_priv")]

INSN = re.compile(r"/\*\s+[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s+[0-9A-Fa-f]{8}\s+\*/\s+(\S+)\s*([^\n#]*)")
WORDS = re.compile(r"^\s*\.word\s+(0x[0-9A-Fa-f]+(?:\s*,\s*0x[0-9A-Fa-f]+)*)\s*(?:#|/\*)\s*(0x[0-9A-Fa-f]{8})")
LUI_CONST = re.compile(r"\$(\w+),\s*(?:\(\s*(0x[0-9A-Fa-f]+)\s*>>\s*16\s*\)|(0x[0-9A-Fa-f]+|\d+))\s*$")
ORI_CONST = re.compile(r"\$(\w+),\s*\$(\w+),\s*(?:\(\s*(0x[0-9A-Fa-f]+)\s*&\s*0xFFFF\s*\)|(-?(?:0x[0-9A-Fa-f]+|\d+)))\s*$")
OFFSET_USE = re.compile(r"(-?(?:0x[0-9A-Fa-f]+|\d+))\(\$(\w+)\)")
DLABEL_REF = re.compile(r"%(?:hi|lo)\(\s*D_([0-9A-Fa-f]{8})\s*(?:\+\s*(0x[0-9A-Fa-f]+|\d+))?\)")


class CensusError(Exception):
    pass


def read_asm(asm_dir: Path):
    """Return (instructions {addr: (mnemonic, operands)}, vutext words {addr: value})."""
    files = sorted(asm_dir.rglob("*.s"))
    if not files:
        raise CensusError(f"nenhum arquivo .s em {asm_dir}")
    code: dict[int, tuple] = {}
    words: dict[int, int] = {}
    for path in files:
        in_vutext = False
        with path.open(encoding="utf-8", errors="replace") as handle:
            for line in handle:
                if line.startswith(".section"):
                    in_vutext = ".vutext" in line
                elif in_vutext:
                    match = WORDS.match(line)
                    if match:
                        base = int(match.group(2), 16)
                        for i, value in enumerate(match.group(1).split(",")):
                            address, value = base + 4 * i, int(value, 16)
                            if words.setdefault(address, value) != value:
                                raise CensusError(f"{path}: palavra divergente em 0x{address:08X}")
                else:
                    match = INSN.search(line)
                    if match:
                        code[int(match.group(1), 16)] = (match.group(2), match.group(3).strip())
    return code, words


def parse_chain(words, start):
    """Parse one DMA chain (cnt... end) carrying VIF MPG uploads at `start`.

    Return (end address, [(vu address, [(lower, upper)])]) or None if the data at
    `start` is not such a chain.
    """
    stream, address = [], start
    while True:
        tag = words.get(address)
        if tag is None:
            return None
        qwc, kind = tag & 0xFFFF, (tag >> 28) & 7
        if kind not in (DMA_CNT, DMA_END) or tag & 0x03FF0000:
            return None
        # The tag's upper 64 bits hold two VIF codes; qwc quadwords follow.
        wanted = [address + 8, address + 12] + [address + 16 + 4 * i for i in range(4 * qwc)]
        if any(a not in words for a in wanted):
            return None
        stream += [words[a] for a in wanted]
        address += 16 + 16 * qwc
        if kind == DMA_END:
            break
    uploads, i = [], 0
    while i < len(stream):
        vif = stream[i]
        command, num, imm = (vif >> 24) & 0x7F, (vif >> 16) & 0xFF, vif & 0xFFFF
        i += 1
        if command == VIF_MPG:
            count = num or 256
            if i + 2 * count > len(stream):
                return None
            uploads.append((imm, [(stream[i + 2 * k], stream[i + 2 * k + 1]) for k in range(count)]))
            i += 2 * count
        elif command not in VIF_NO_OPERAND:
            return None
    return (address, uploads) if uploads else None


def is_branch(pair) -> bool:
    lower, upper = pair
    return not upper & UPPER_I_BIT and lower >> 25 == VU_B


def dispatch_table(instructions):
    """(slots, [(slot, target instruction)]) of the jump table opening a program.

    A slot is two instructions: `B target` followed by anything, or a pair of lower
    NOPs (the upper halves may hold work). The table ends at the first other pair,
    or where its own branches land. Branch targets wrap at the size of the VU
    micro memory: 512 instructions on VU0, 2048 on VU1 (a program above 512 is VU1).
    """
    memory = 2048 if len(instructions) > 512 else 512
    entries, slot = [], 0
    while 2 * slot + 1 < len(instructions):
        first, second = instructions[2 * slot], instructions[2 * slot + 1]
        # The table cannot run into the code that its own branches jump to.
        if entries and 2 * slot >= min(target for _, target in entries):
            break
        if is_branch(first):
            offset = first[0] & 0x7FF
            offset -= 0x800 if offset & 0x400 else 0
            entries.append((slot, (2 * slot + 1 + offset) % memory))
        elif not (first[0] == LOWER_NOP and second[0] == LOWER_NOP):
            break
        slot += 1
    return (slot, entries) if entries else (0, [])


def vu_blocks(words):
    """Find every MPG upload chain in .vutext, on quadword boundaries."""
    if not words:
        raise CensusError("seção .vutext não encontrada no asm")
    blocks, address, end = [], (min(words) + 15) & ~15, max(words) + 4
    while address < end:
        parsed = parse_chain(words, address)
        if parsed is None:
            address += 16
            continue
        stop, uploads = parsed
        instructions = [pair for _, chunk in uploads for pair in chunk]
        slots, entries = dispatch_table(instructions)
        blocks.append({
            "start": address, "end": stop, "vu_address": uploads[0][0], "uploads": len(uploads),
            "instructions": len(instructions), "slots": slots, "entries": entries,
            "xgkick": sum(1 for lo, up in instructions
                          if not up & UPPER_I_BIT and lo & XGKICK_MASK == XGKICK),
        })
        address = stop
    if not blocks:
        raise CensusError(".vutext sem cadeia DMA com VIF MPG: formato diferente do esperado")
    return blocks


def mmio_category(value):
    if value & 0xF:  # hardware registers are quadword aligned; anything else is a mask or a number
        return None
    for low, high, name in MMIO:
        if low <= value < high:
            return name
    return None


def code_sites(code, blocks):
    """Yield (address, category, detail) for the graphics related instructions."""
    pending: dict[str, tuple] = {}  # register -> (lui address, constant so far)
    previous = None

    def flush(register):
        if register in pending:
            address, value = pending.pop(register)
            category = mmio_category(value)
            if category:
                yield address, category, f"0x{value:08X}"

    for address in sorted(code):
        if previous is not None and address != previous + 4:
            for register in list(pending):
                yield from flush(register)
        previous = address
        mnemonic, operands = code[address]
        if mnemonic == "lui":
            match = LUI_CONST.search(operands)
            if match:
                register = match.group(1)
                yield from flush(register)
                high = int(match.group(2), 0) >> 16 if match.group(2) else int(match.group(3), 0)
                if high in VIF_LUI:
                    yield address, VIF_LUI[high], f"0x{high:04X}0000"
                if high in (0x1000, 0x1001, 0x1200):  # 0x1001: negative offset form
                    pending[register] = (address, high << 16)
        elif mnemonic in ("ori", "addiu"):
            match = ORI_CONST.search(operands)
            if match and match.group(2) in pending:
                low = int(match.group(3) or match.group(4), 0)
                lui_address, value = pending.pop(match.group(2))
                value = value + low if mnemonic == "addiu" else value | (low & 0xFFFF)
                pending[match.group(1)] = (lui_address, value & 0xFFFFFFFF)
        else:
            use = OFFSET_USE.search(operands)
            if use and use.group(2) in pending:
                lui_address, value = pending[use.group(2)]
                target = value + int(use.group(1), 0)
                category = mmio_category(target)
                if category:
                    yield lui_address, category, f"0x{target:08X}"
                    del pending[use.group(2)]

        if mnemonic in ("jal", "j") and operands in DMA_CALLS:
            detail = "-"
            if DMA_CALLS[operands] == "chamada_dma_canal":
                # Channel index when it is a constant: delay slot first, then the previous one.
                for near in (address + 4, address - 4):
                    argument = CHANNEL_ARG.search(code.get(near, ("", ""))[1])
                    if argument:
                        detail = f"canal={int(argument.group(1), 0)}"
                        break
                    if code.get(near, ("", ""))[1].startswith("$a0,"):
                        break
            yield address, DMA_CALLS[operands], detail
        if mnemonic in ("vcallms", "vcallmsr"):
            yield address, "vu0_" + mnemonic, operands
        for match in DLABEL_REF.finditer(operands):
            target = int(match.group(1), 16) + int(match.group(2) or "0", 0)
            # %hi and %lo name the same symbol; report the %lo use only.
            if match.group(0).startswith("%lo"):
                for index, block in enumerate(blocks):
                    if block["start"] <= target < block["end"]:
                        yield address, "vu_upload_ref", chr(ord("A") + index)
    for register in list(pending):
        yield from flush(register)


def load_functions(census: Path):
    data = json.loads(census.read_text(encoding="utf-8-sig"))
    if not isinstance(data, dict) or "functions" not in data:
        raise CensusError(f"{census}: falta a chave 'functions'")
    try:
        return sorted((int(f["start"], 0), f["size"], f["name"], f["origin"], f.get("status", "asm"))
                      for f in data["functions"])
    except (KeyError, TypeError) as error:
        raise CensusError(f"{census}: função sem o campo {error}") from None


def read_table(path: Path, columns):
    lines = path.read_text(encoding="utf-8-sig").splitlines()
    header = lines[0].split("\t") if lines else []
    missing = [c for c in columns if c not in header]
    if missing:
        raise CensusError(f"{path}: cabeçalho sem as colunas {', '.join(missing)}")
    return [dict(zip(header, line.split("\t"))) for line in lines[1:] if line]


def census(asm_dir: Path, census_path: Path, closure: Path, blockers: Path) -> str:
    code, words = read_asm(asm_dir)
    blocks = vu_blocks(words)
    functions = load_functions(census_path)
    starts = [f[0] for f in functions]
    render = [r for r in read_table(closure, ["raiz", "bytes", "bytes_c", "pct_bytes_c"]) if r["raiz"] == "render"]
    # blockers.tsv lists the asm functions reachable from each root.
    blocker = {r["funcao"]: r for r in read_table(blockers, ["funcao", "bytes_desbloqueados", "raizes"])}

    def owner(address):
        i = bisect.bisect_right(starts, address) - 1
        if i >= 0 and address < functions[i][0] + functions[i][1]:
            return functions[i]
        return None

    out = ["tipo\tendereco\tcategoria\tfuncao\torigem\tstatus\trender_asm\tvalor"]

    def row(kind, address, category, value, function=None):
        name, origin, status, in_render = "-", "-", "-", "-"
        if function:
            _, _, name, origin, status = function
            roots = blocker.get(name, {}).get("raizes", "").split(",")
            # blockers.tsv lists asm functions only: it says nothing about C ones.
            in_render = "-" if status == "c" else "sim" if "render" in roots else "nao"
        out.append(f"{kind}\t0x{address:08X}\t{category}\t{name}\t{origin}\t{status}\t{in_render}\t{value}")

    for index, block in enumerate(blocks):
        label = chr(ord("A") + index)
        row("bloco_vu", block["start"], label,
            f"fim=0x{block['end']:08X};instrucoes={block['instructions']};bytes_codigo={8 * block['instructions']};"
            f"mpg={block['uploads']};endereco_vu={block['vu_address']};posicoes_tabela={block['slots']};"
            f"entradas={len(block['entries'])};xgkick={block['xgkick']}")
        for slot, target in block["entries"]:
            row("entrada_vu", block["start"], label, f"posicao={slot};instrucao={2 * slot};destino={target}")

    totals: dict[tuple, int] = {}
    senders: dict[tuple, set] = {}  # function that builds or sends packets -> categories
    for address, category, detail in sorted(set(code_sites(code, blocks))):
        function = owner(address)
        row("local", address, category, detail, function)
        key = (category, function[3] if function else "-")
        totals[key] = totals.get(key, 0) + 1
        # Display registers and VU0 macro calls do not build or send packets.
        if function and category != "reg_gs_priv" and not category.startswith("vu0_"):
            senders.setdefault(function, set()).add(category)
    for function, categories in sorted(senders.items()):
        start, size, name = function[:3]
        row("funcao", start, "envio", f"tamanho={size};bytes_desbloqueados="
            f"{blocker.get(name, {}).get('bytes_desbloqueados', '-')};categorias={','.join(sorted(categories))}",
            function)
    for origin in sorted({f[3] for f in senders}):
        group = [f for f in senders if f[3] == origin]
        in_render = [f for f in group if f[4] != "c" and "render" in
                     blocker.get(f[2], {}).get("raizes", "").split(",")]
        in_c = [f for f in group if f[4] == "c"]
        out.append(f"resumo	-	envio	-	{origin}	-	-	funcoes={len(group)};bytes={sum(f[1] for f in group)};"
                   f"funcoes_c={len(in_c)};bytes_c={sum(f[1] for f in in_c)};"
                   f"funcoes_asm_render={len(in_render)};bytes_asm_render={sum(f[1] for f in in_render)}")
    for (category, origin), count in sorted(totals.items()):
        out.append(f"total\t-\t{category}\t-\t{origin}\t-\t-\t{count}")
    for r in render:
        out.append(f"fechamento\t-\trender\t-\t-\t-\t-\tbytes={r['bytes']};bytes_c={r['bytes_c']};"
                   f"pct_bytes_c={r['pct_bytes_c']}")
    return "\n".join(out) + "\n"


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--asm", type=Path, default=ROOT / "decomp/asm")
    parser.add_argument("--census", type=Path, default=ROOT / "docs/census/functions.json")
    parser.add_argument("--closure", type=Path, default=ROOT / "docs/progress/closure.tsv")
    parser.add_argument("--blockers", type=Path, default=ROOT / "docs/progress/blockers.tsv")
    parser.add_argument("--out", type=Path, default=ROOT / "docs/port/gfx_census.tsv")
    args = parser.parse_args(argv)
    try:
        text = census(args.asm, args.census, args.closure, args.blockers)
    except (CensusError, OSError, ValueError) as error:
        print(f"erro: {error}", file=sys.stderr)
        return 1
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(text, encoding="utf-8", newline="\n")
    print(f"{args.out}: {text.count(chr(10)) - 1} linhas")
    return 0


if __name__ == "__main__":
    sys.exit(main())
