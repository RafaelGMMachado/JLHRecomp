#!/usr/bin/env python3
"""Read-only reader for PCSX2 GS dumps (`.gs` and `.gs.xz`).

Written from the format description in docs/port/GRAPHICS_RESEARCH.md; it holds no
emulator code. Anything that does not match the description is an error.

Layout (little-endian): u32 0xFFFFFFFF, u32 header_size, header (9 u32 first;
serial and screenshot offsets count from byte 8), `state_size` bytes of GS state,
8192 bytes of privileged registers, then packets until the end of the file.
"""
from __future__ import annotations

import argparse
import lzma
import struct
import sys
from pathlib import Path
from typing import NamedTuple

MAGIC = 0xFFFFFFFF
XZ_MAGIC = b"\xfd7zXZ\x00"
ZSTD_MAGIC = b"\x28\xb5\x2f\xfd"
HEADER = struct.Struct("<9I")
HEADER_FIELDS = ("state_version", "state_size", "serial_offset", "serial_size", "crc",
                 "width", "height", "screenshot_offset", "screenshot_size")
REGISTERS_SIZE = 8192

TRANSFER, VSYNC, READ_FIFO, REGISTERS = 0, 1, 2, 3
# Transfer path byte -> GIF path. 0 is the old PATH1 encoding, which is refused.
TRANSFER_PATHS = {1: "PATH2", 2: "PATH3", 3: "PATH1"}


class DumpError(Exception):
    pass


class Packet(NamedTuple):
    kind: int
    value: object  # Transfer: GIF path name; VSync: field; ReadFIFO: size; Registers: None
    data: bytes


class GsDump(NamedTuple):
    header: dict
    serial: str
    state: bytes
    registers: bytes
    packets: list


def decompress(raw: bytes, name: str) -> bytes:
    if raw.startswith(ZSTD_MAGIC) or name.lower().endswith(".zst"):
        raise DumpError("dump .zst não é suportado; grave com compressão xz ou sem compressão no PCSX2")
    if raw.startswith(XZ_MAGIC) or name.lower().endswith(".xz"):
        try:
            return lzma.decompress(raw, format=lzma.FORMAT_XZ)
        except lzma.LZMAError as error:
            raise DumpError(f"fluxo xz inválido ou truncado: {error}") from error
    return raw


def parse(data: bytes) -> GsDump:
    position = 0

    def take(size, what):
        nonlocal position
        if position + size > len(data):
            raise DumpError(f"arquivo truncado em {what}: byte {position}, faltam "
                            f"{position + size - len(data)} de {size}")
        chunk = data[position:position + size]
        position += size
        return chunk

    magic, header_size = struct.unpack("<II", take(8, "início"))
    if magic != MAGIC:
        raise DumpError("não é um dump no formato atual (esperado 0xFFFFFFFF no início); "
                        "o formato antigo não é suportado")
    if header_size < HEADER.size:
        raise DumpError(f"header_size {header_size} menor que o cabeçalho de {HEADER.size} bytes")
    block = take(header_size, "cabeçalho")
    header = dict(zip(HEADER_FIELDS, HEADER.unpack_from(block)))
    for part in ("serial", "screenshot"):
        offset, size = header[part + "_offset"], header[part + "_size"]
        if size and (offset < HEADER.size or offset + size > header_size):
            raise DumpError(f"{part} fora do cabeçalho (offset {offset}, tamanho {size})")
    serial = block[header["serial_offset"]:header["serial_offset"] + header["serial_size"]]
    state = take(header["state_size"], "estado do GS")
    registers = take(REGISTERS_SIZE, "registradores privilegiados")

    packets = []
    while position < len(data):
        start = position
        kind = take(1, "id de pacote")[0]
        if kind == TRANSFER:
            path, size = struct.unpack("<BI", take(5, "cabeçalho de Transfer"))
            if path == 0:
                raise DumpError(f"byte {start}: Transfer com path 0 (PATH1 no formato antigo) não é suportado")
            if path not in TRANSFER_PATHS:
                raise DumpError(f"byte {start}: path de Transfer desconhecido: {path}")
            packets.append(Packet(kind, TRANSFER_PATHS[path], take(size, "dados de Transfer")))
        elif kind == VSYNC:
            packets.append(Packet(kind, take(1, "VSync")[0], b""))
        elif kind == READ_FIFO:
            packets.append(Packet(kind, struct.unpack("<I", take(4, "ReadFIFO"))[0], b""))
        elif kind == REGISTERS:
            packets.append(Packet(kind, None, take(REGISTERS_SIZE, "pacote Registers")))
        else:
            raise DumpError(f"byte {start}: id de pacote desconhecido: {kind}")
    return GsDump(header, serial.rstrip(b"\0").decode("ascii", "replace"), state, registers, packets)


def load(path) -> GsDump:
    path = Path(path)
    try:
        raw = path.read_bytes()
    except OSError as error:
        raise DumpError(f"não foi possível ler {path}: {error}") from error
    return parse(decompress(raw, path.name))


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("dump", type=Path)
    args = parser.parse_args(argv)
    try:
        dump = load(args.dump)
    except DumpError as error:
        print(f"erro: {error}", file=sys.stderr)
        return 1
    kinds = [p.kind for p in dump.packets]
    print(f"serial: {dump.serial or '-'}")
    print(", ".join(f"{k}={v}" for k, v in dump.header.items()))
    print(f"pacotes: transfer={kinds.count(TRANSFER)} vsync={kinds.count(VSYNC)} "
          f"readfifo={kinds.count(READ_FIFO)} registers={kinds.count(REGISTERS)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
