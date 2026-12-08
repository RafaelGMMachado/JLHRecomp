#!/usr/bin/env python3
"""Statistics of a GS dump: bytes per GIF path and the GS features a frame uses.

GIFtag and register layouts follow public community documentation (ps2tek).

Limits: the initial GS state of the dump is not decoded, so primitives drawn before
a register is written inside the dump report it as "desconhecido", and PRMODECONT
is assumed to be 1 (attributes from PRIM) until written.
"""
from __future__ import annotations

import argparse
import json
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gsdump  # noqa: E402

PACKED, REGLIST, IMAGE = 0, 1, 2
PSM = {0x00: "PSMCT32", 0x01: "PSMCT24", 0x02: "PSMCT16", 0x0A: "PSMCT16S", 0x13: "PSMT8",
       0x14: "PSMT4", 0x1B: "PSMT8H", 0x24: "PSMT4HL", 0x2C: "PSMT4HH", 0x30: "PSMZ32",
       0x31: "PSMZ24", 0x32: "PSMZ16", 0x3A: "PSMZ16S"}
PRIMITIVES = ["ponto", "linha", "line_strip", "triangulo", "triangle_strip", "triangle_fan",
              "sprite", "reservado"]
VERTICES = [1, 2, 2, 3, 3, 3, 2, 0]
STRIPS = {2, 4, 5}  # keep the previous vertices after a primitive
UNKNOWN = "desconhecido"
ZTST = ["NEVER", "ALWAYS", "GEQUAL", "GREATER"]
ATST = ["NEVER", "ALWAYS", "LESS", "LEQUAL", "EQUAL", "GEQUAL", "GREATER", "NOTEQUAL"]
AFAIL = ["KEEP", "FB_ONLY", "ZB_ONLY", "RGB_ONLY"]


def bits(value, low, count):
    return (value >> low) & ((1 << count) - 1)


def psm_name(code):
    return PSM.get(code, f"PSM_0x{code:02X}")


class Gs:
    """The registers needed to describe each primitive."""

    def __init__(self):
        self.prim = None
        self.prmodecont = 1
        self.prmode = 0
        self.context = {}  # (register, context) -> value
        self.registers = {}
        self.queue = 0
        self.counts = {name: Counter() for name in
                       ("primitivas", "atributos", "texturas", "framebuffers", "zbuffers", "blend",
                        "testes", "transferencias", "registradores")}
        self.drawn = set()  # framebuffer base, in 64-word blocks
        self.sampled = Counter()  # texture base of textured primitives
        self.not_drawn = 0

    def write(self, address, value):
        self.counts["registradores"][f"0x{address:02X}"] += 1
        if address == 0x00:
            self.prim, self.queue = value & 0x7FF, 0
        elif address in (0x04, 0x05):
            self.kick(True)
        elif address in (0x0C, 0x0D):
            self.kick(False)
        elif address in (0x06, 0x07):
            self.context["tex0", address - 0x06] = value
        elif address in (0x16, 0x17):  # TEX2 replaces only the format and CLUT fields of TEX0
            key = ("tex0", address - 0x16)
            if key in self.context:
                mask = (0x3F << 20) | (((1 << 27) - 1) << 37)
                self.context[key] = (self.context[key] & ~mask) | (value & mask)
        elif address == 0x1A:
            self.prmodecont = value & 1
        elif address == 0x1B:
            self.prmode = value & 0x7F8
        elif address in (0x42, 0x43):
            self.context["alpha", address - 0x42] = value
        elif address in (0x47, 0x48):
            self.context["test", address - 0x47] = value
        elif address in (0x4C, 0x4D):
            self.context["frame", address - 0x4C] = value
        elif address in (0x4E, 0x4F):
            self.context["zbuf", address - 0x4E] = value
        elif address in (0x45, 0x49, 0x50):
            self.registers[address] = value
        elif address == 0x53:
            self.transfer(value & 3)

    def transfer(self, direction):
        name = ["host_para_local", "local_para_host", "local_para_local", "desativada"][direction]
        blit = self.registers.get(0x50)
        if blit is None:
            formats = UNKNOWN
        elif direction == 0:
            formats = psm_name(bits(blit, 56, 6))
        elif direction == 1:
            formats = psm_name(bits(blit, 24, 6))
        else:
            formats = f"{psm_name(bits(blit, 24, 6))}->{psm_name(bits(blit, 56, 6))}"
        self.counts["transferencias"][f"{name} {formats}"] += 1

    def kick(self, drawing):
        if self.prim is None:
            self.counts["primitivas"][UNKNOWN + " (vértice sem PRIM)"] += 1
            return
        kind = self.prim & 7
        needed = VERTICES[kind]
        if not needed:
            return
        self.queue += 1
        if self.queue < needed:
            return
        self.queue = needed - 1 if kind in STRIPS else 0
        if drawing:
            self.draw(kind)
        else:
            self.not_drawn += 1

    def draw(self, kind):
        count = self.counts
        attributes = self.prim if self.prmodecont else self.prmode
        context = bits(attributes, 9, 1)
        count["primitivas"][PRIMITIVES[kind]] += 1
        for bit, name in ((3, "gouraud"), (4, "textura"), (5, "fog"), (6, "alpha_blend"),
                          (7, "antialias"), (8, "uv")):
            if bits(attributes, bit, 1):
                count["atributos"][name] += 1

        frame = self.context.get(("frame", context))
        if frame is None:
            count["framebuffers"][UNKNOWN] += 1
        else:
            base = bits(frame, 0, 9) * 32
            self.drawn.add(base)
            masked = " com máscara" if bits(frame, 32, 32) else ""
            count["framebuffers"][f"base=0x{base:04X} largura={bits(frame, 16, 6) * 64} "
                                  f"{psm_name(bits(frame, 24, 6))}{masked}"] += 1

        zbuf = self.context.get(("zbuf", context))
        count["zbuffers"][UNKNOWN if zbuf is None else
                          f"{psm_name(0x30 | bits(zbuf, 24, 4))} escrita={'nao' if bits(zbuf, 32, 1) else 'sim'}"] += 1

        if bits(attributes, 4, 1):
            tex0 = self.context.get(("tex0", context))
            if tex0 is None:
                count["texturas"][UNKNOWN] += 1
            else:
                code = bits(tex0, 20, 6)
                clut = f" CLUT {psm_name(bits(tex0, 51, 4))} CSM{bits(tex0, 55, 1) + 1}" \
                    if code in (0x13, 0x14, 0x1B, 0x24, 0x2C) else ""
                tfx = ["MODULATE", "DECAL", "HIGHLIGHT", "HIGHLIGHT2"][bits(tex0, 35, 2)]
                count["texturas"][f"{psm_name(code)}{clut} {tfx}"] += 1
                self.sampled[bits(tex0, 0, 14)] += 1

        if bits(attributes, 6, 1):
            alpha = self.context.get(("alpha", context))
            if alpha is None:
                count["blend"][UNKNOWN] += 1
            else:
                color = ["Cs", "Cd", "0", "reservado"]
                a, b, c, d = (bits(alpha, shift, 2) for shift in (0, 2, 4, 6))
                factor = ["As", "Ad", f"FIX({bits(alpha, 32, 8)})", "reservado"][c]
                count["blend"][f"({color[a]}-{color[b]})*{factor}+{color[d]}"] += 1

        test = self.context.get(("test", context))
        if test is None:
            count["testes"][UNKNOWN] += 1
        else:
            if bits(test, 0, 1):
                count["testes"][f"alpha {ATST[bits(test, 1, 3)]} falha={AFAIL[bits(test, 12, 2)]}"] += 1
            if bits(test, 14, 1):
                count["testes"][f"alpha de destino DATM={bits(test, 15, 1)}"] += 1
            if bits(test, 16, 1):
                count["testes"][f"profundidade {ZTST[bits(test, 17, 2)]}"] += 1
        if self.registers.get(0x45, 0) & 1:
            count["atributos"]["dithering"] += 1
        if self.registers.get(0x49, 0) & 1:
            count["atributos"]["pabe"] += 1


class GifPath:
    """GIF packet decoder of one path; a packet may span several transfers."""

    def __init__(self, gs):
        self.gs = gs
        self.pending = b""
        self.loops = 0  # PACKED/REGLIST: registers left; IMAGE: quadwords left
        self.mode = PACKED
        self.regs = []
        self.index = 0
        self.tags = Counter()
        self.image_bytes = 0

    def feed(self, data):
        data = self.pending + data
        end = len(data) - len(data) % 16
        for offset in range(0, end, 16):
            self.quadword(int.from_bytes(data[offset:offset + 16], "little"))
        self.pending = data[end:]

    def incomplete(self):
        return bool(self.loops or self.pending)

    def quadword(self, value):
        if not self.loops:
            self.tag(value)
        elif self.mode == PACKED:
            self.packed(self.next_register(), value)
        elif self.mode == REGLIST:
            for half in (value & (1 << 64) - 1, value >> 64):
                if not self.loops:
                    break  # padding of an odd register count
                register = self.next_register()
                if register < 0x0E:
                    self.gs.write(register, half)
        else:
            self.image_bytes += 16
            self.loops -= 1

    def next_register(self):
        register = self.regs[self.index]
        self.index = (self.index + 1) % len(self.regs)
        self.loops -= 1
        return register

    def tag(self, value):
        nloop, flag = bits(value, 0, 15), bits(value, 58, 2)
        nreg = bits(value, 60, 4) or 16
        self.mode = IMAGE if flag >= IMAGE else flag
        self.tags[["PACKED", "REGLIST", "IMAGE"][self.mode]] += 1
        self.regs = [bits(value, 64 + 4 * i, 4) for i in range(nreg)]
        self.index = 0
        self.loops = nloop if self.mode == IMAGE else nloop * nreg
        if self.mode == PACKED and nloop and bits(value, 46, 1):
            self.gs.write(0x00, bits(value, 47, 11))

    def packed(self, register, value):
        gs = self.gs
        if register == 0x0E:  # A+D
            gs.write(bits(value, 64, 8), value & (1 << 64) - 1)
        elif register in (0x04, 0x05):  # ADC (bit 111) turns the kick into XYZF3/XYZ3
            gs.write(register + 8 if bits(value, 111, 1) else register, value & (1 << 64) - 1)
        elif register not in (0x0B, 0x0F):
            # Only the vertex kicks and the 64-bit A+D style registers matter here.
            gs.write(register, value & (1 << 64) - 1)


def collect(dump: gsdump.GsDump) -> dict:
    gs = Gs()
    paths = {}
    transfers, sizes = Counter(), Counter()
    vsyncs = fifo = registers = 0
    for packet in dump.packets:
        if packet.kind == gsdump.TRANSFER:
            name = packet.value
            transfers[name] += 1
            sizes[name] += len(packet.data)
            paths.setdefault(name, GifPath(gs)).feed(packet.data)
        elif packet.kind == gsdump.VSYNC:
            vsyncs += 1
        elif packet.kind == gsdump.READ_FIFO:
            fifo += 1
        else:
            registers += 1
    result = {
        "serial": dump.serial, "state_version": dump.header["state_version"],
        "vsyncs": vsyncs, "read_fifo": fifo, "pacotes_registers": registers,
        "paths": {name: {"transfers": transfers[name], "bytes": sizes[name],
                         "giftags": dict(sorted(paths[name].tags.items())),
                         "bytes_imagem": paths[name].image_bytes,
                         "incompleto": paths[name].incomplete()}
                  for name in sorted(paths)},
        "vertices_sem_desenho": gs.not_drawn,
        "framebuffer_como_textura": {f"base=0x{base:04X}": count for base, count in sorted(gs.sampled.items())
                                     if base in gs.drawn},
    }
    result.update({name: dict(sorted(counter.items())) for name, counter in gs.counts.items()})
    return result


def report(stats: dict) -> str:
    out = []
    for key, value in stats.items():
        if not isinstance(value, dict):
            out.append(f"{key}: {value}")
            continue
        out.append(f"{key}:" + ("" if value else " nenhum"))
        out += [f"  {name}: {item}" for name, item in value.items()]
    return "\n".join(out) + "\n"


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("dump", type=Path)
    parser.add_argument("--json", action="store_true", help="saída em JSON")
    args = parser.parse_args(argv)
    try:
        stats = collect(gsdump.load(args.dump))
    except gsdump.DumpError as error:
        print(f"erro: {error}", file=sys.stderr)
        return 1
    print(json.dumps(stats, indent=2, ensure_ascii=False) if args.json else report(stats), end="")
    return 0


if __name__ == "__main__":
    sys.exit(main())
