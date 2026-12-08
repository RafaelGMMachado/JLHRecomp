#!/usr/bin/env python3
"""Read a full 32 MiB EE RAM snapshot from a running PCSX2 over PINE."""

from __future__ import annotations

import argparse
import hashlib
import json
import socket
import struct
import sys
from datetime import datetime, timezone
from pathlib import Path

RAM_SIZE = 0x02000000
READ64 = 3
MSG_VERSION = 8
MSG_TITLE = 0x0B
MSG_ID = 0x0C
MSG_UUID = 0x0D
MSG_STATUS = 0x0F
IPC_OK = 0
MAX_COMMANDS = 50_000  # PCSX2 documents this as the safe batch size.
JLH_WIDESCREEN_WORDS = {
    0x001BBDE8: (0x3C014248, 0x3C014285),
    0x001BBE70: (0x3C013EEE, 0x3C013F1F),
    0x001BBE74: (0x3421EEEF, 0x34214A25),
    0x0019054C: (0x3C013EEE, 0x3C013F1F),
    0x00190550: (0x3421EEEF, 0x34214A25),
}


class PineClient:
    def __init__(self, host: str, port: int, timeout: float) -> None:
        self.sock = socket.create_connection((host, port), timeout=timeout)
        self.sock.settimeout(timeout)

    def close(self) -> None:
        self.sock.close()

    def command(self, payload: bytes) -> bytes:
        self.sock.sendall(struct.pack("<I", len(payload) + 4) + payload)
        header = self._recv_exact(4)
        size = struct.unpack("<I", header)[0]
        if size < 5 or size > 450_000:
            raise RuntimeError(f"Tamanho de resposta PINE inválido: {size}")
        rest = self._recv_exact(size - 4)
        if rest[0] != IPC_OK:
            raise RuntimeError("PCSX2 rejeitou a consulta PINE; confirme jogo carregado e PINE ativo.")
        return rest[1:]

    def _recv_exact(self, count: int) -> bytes:
        chunks = bytearray()
        while len(chunks) < count:
            block = self.sock.recv(count - len(chunks))
            if not block:
                raise ConnectionError("PCSX2 encerrou a conexão PINE durante a leitura.")
            chunks.extend(block)
        return bytes(chunks)

    def string(self, opcode: int) -> str:
        result = self.command(bytes([opcode]))
        if len(result) < 4:
            raise RuntimeError("Resposta PINE curta demais para string.")
        length = struct.unpack_from("<I", result)[0]
        return result[4:4 + length].split(b"\0", 1)[0].decode("utf-8", "replace")

    def metadata(self) -> dict[str, object]:
        status_data = self.command(bytes([MSG_STATUS]))
        status_code = struct.unpack("<I", status_data[:4])[0]
        statuses = {0: "running", 1: "paused", 2: "shutdown"}
        return {
            "pcsx2_version": self.string(MSG_VERSION),
            "game_title": self.string(MSG_TITLE),
            "game_id": self.string(MSG_ID),
            "game_crc": self.string(MSG_UUID),
            "emulator_status": statuses.get(status_code, f"unknown:{status_code}"),
            "captured_utc": datetime.now(timezone.utc).isoformat(),
            "ram_size": RAM_SIZE,
            "address_range": "0x00000000..0x01FFFFFF",
            "method": "PCSX2 PINE MsgRead64, read-only",
        }

    def dump_ram(self, output: Path, chunk_commands: int) -> None:
        output.parent.mkdir(parents=True, exist_ok=True)
        if output.exists():
            raise FileExistsError(f"Recuso sobrescrever snapshot existente: {output}")
        tmp = output.with_name(output.name + ".partial")
        if tmp.exists():
            raise FileExistsError(f"Remova ou renomeie o arquivo parcial existente: {tmp}")
        try:
            with tmp.open("xb") as stream:
                total = RAM_SIZE // 8
                for first in range(0, total, chunk_commands):
                    count = min(chunk_commands, total - first)
                    request = bytearray(5 * count)
                    for i in range(count):
                        offset = i * 5
                        request[offset] = READ64
                        struct.pack_into("<I", request, offset + 1, (first + i) * 8)
                    reply = self.command(request)
                    expected = count * 8
                    if len(reply) != expected:
                        raise RuntimeError(f"Lote PINE retornou {len(reply)} bytes; esperado {expected}.")
                    stream.write(reply)
                    print(f"RAM: {(first + count) * 8:>10,} / {RAM_SIZE:,} bytes", flush=True)
            tmp.replace(output)
        except BaseException:
            # Remove this invocation's incomplete file so it cannot be mistaken for a snapshot.
            tmp.unlink(missing_ok=True)
            raise


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--host", default="127.0.0.1")
    parser.add_argument("--port", type=int, default=28011)
    parser.add_argument("--timeout", type=float, default=60.0)
    parser.add_argument("--chunk-commands", type=int, default=MAX_COMMANDS)
    parser.add_argument("--output", type=Path, default=Path("local-data/runtime/ee-ram.bin"))
    args = parser.parse_args()
    if not 1 <= args.chunk_commands <= MAX_COMMANDS:
        parser.error(f"--chunk-commands deve estar entre 1 e {MAX_COMMANDS}.")
    try:
        client = PineClient(args.host, args.port, args.timeout)
    except OSError as exc:
        print(f"Não conectou ao PINE em {args.host}:{args.port}: {exc}", file=sys.stderr)
        print("Inicie o jogo no PCSX2 e ative PINE em Configurações > Avançado > PINE.", file=sys.stderr)
        return 2
    try:
        metadata = client.metadata()
        print(json.dumps(metadata, indent=2, ensure_ascii=False))
        if metadata["emulator_status"] == "shutdown":
            raise RuntimeError("Não há jogo carregado no PCSX2.")
        if metadata["emulator_status"] != "paused":
            raise RuntimeError("Pause o jogo no PCSX2 antes da captura; isso evita uma RAM inconsistente durante a leitura.")
        sidecar = args.output.with_suffix(args.output.suffix + ".json")
        if sidecar.exists():
            raise FileExistsError(f"Recuso sobrescrever metadados existentes: {sidecar}")
        # Use a fresh client for the large batched reads. PCSX2 2.9.211 accepts
        # the metadata queries and large reads separately but rejects a large
        # read packet when it follows those queries on the same connection.
        client.close()
        client = PineClient(args.host, args.port, args.timeout)
        client.dump_ram(args.output, args.chunk_commands)
        digest = hashlib.sha256()
        with args.output.open("rb") as stream:
            for block in iter(lambda: stream.read(1024 * 1024), b""):
                digest.update(block)
        with args.output.open("rb") as stream:
            stream.seek(0x005ADD48)
            phase = stream.read(16).split(b"\0", 1)[0].decode("ascii", "replace")
            stream.seek(0x003F7604)
            difficulty = int.from_bytes(stream.read(4), "little")
            observed_words = {}
            for address in JLH_WIDESCREEN_WORDS:
                stream.seek(address)
                observed_words[f"0x{address:08X}"] = int.from_bytes(stream.read(4), "little")
        all_stock = all(observed_words[f"0x{address:08X}"] == stock for address, (stock, _) in JLH_WIDESCREEN_WORDS.items())
        all_widescreen = all(observed_words[f"0x{address:08X}"] == wide for address, (_, wide) in JLH_WIDESCREEN_WORDS.items())
        metadata["snapshot_sha256"] = digest.hexdigest()
        metadata["memory_observations"] = {
            "phase_address": "0x005ADD48",
            "phase": phase,
            "difficulty_address": "0x003F7604",
            "difficulty_id": difficulty,
            "widescreen_patch_words": observed_words,
            "widescreen_patch_state": "stock" if all_stock else "widescreen-patched" if all_widescreen else "mixed-or-unknown",
        }
        sidecar.write_text(json.dumps(metadata, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
        print(f"Snapshot gravado: {args.output}")
        print(f"Metadados gravados: {sidecar}")
        return 0
    except (OSError, RuntimeError, ConnectionError, struct.error) as exc:
        print(f"Captura PINE falhou: {exc}", file=sys.stderr)
        return 2
    finally:
        client.close()


if __name__ == "__main__":
    raise SystemExit(main())
