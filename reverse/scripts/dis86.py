#!/usr/bin/env python3
"""
dis86.py — минимальный дизассемблер 8086/80186 для KB2.EXE (нужен там, где Ghidra
теряет регистровые аргументы длинной арифметики Borland: LongMul/LongDiv и т.п.).

  python scripts/dis86.py FUN_1000_333b            вся функция (до следующей функции)
  python scripts/dis86.py 1000:3400 1000:3480      диапазон SEG:OFF
  python scripts/dis86.py FUN_1000_333b --grep 288b:09a8 -B 12   контекст вокруг вызовов

Вызовы far аннотируются именами из docs/function_map.json; ближние смещения DS
подписываются как [DS:xxxx]. Относительные переходы показываются как SEG:OFF.
"""
import json
import os
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
HDR = 0x1DD0
R16 = ["ax", "cx", "dx", "bx", "sp", "bp", "si", "di"]
R8 = ["al", "cl", "dl", "bl", "ah", "ch", "dh", "bh"]
SEG = ["es", "cs", "ss", "ds"]
RM16 = ["bx+si", "bx+di", "bp+si", "bp+di", "si", "di", "bp", "bx"]
ALU = ["add", "or", "adc", "sbb", "and", "sub", "xor", "cmp"]
SHF = ["rol", "ror", "rcl", "rcr", "shl", "shr", "sal", "sar"]
JCC = ["jo", "jno", "jb", "jae", "je", "jne", "jbe", "ja", "js", "jns", "jp", "jnp", "jl", "jge", "jle", "jg"]


class Dis:
    def __init__(self, data, seg, off):
        self.d, self.seg, self.p0 = data, seg, off

    def run(self, start, end, names):
        p = start
        out = []
        while p < end:
            try:
                txt, n = self.one(p, names)
            except IndexError:
                break
            out.append((p, self.d[self.fo(p):self.fo(p) + n].hex(), txt))
            p += n
        return out

    def fo(self, off):
        return HDR + (self.seg - 0x1000) * 16 + off

    def b(self, off):
        return self.d[self.fo(off)]

    def w(self, off):
        return struct.unpack_from("<H", self.d, self.fo(off))[0]

    def sw(self, off):
        return struct.unpack_from("<h", self.d, self.fo(off))[0]

    def sb(self, off):
        return struct.unpack_from("<b", self.d, self.fo(off))[0]

    def modrm(self, p, wide, segpfx):
        m = self.b(p)
        mod, reg, rm = m >> 6, (m >> 3) & 7, m & 7
        n = 1
        if mod == 3:
            return (R16 if wide else R8)[rm], reg, n
        if mod == 0 and rm == 6:
            disp = self.w(p + 1)
            n += 2
            s = f"[{segpfx + ':' if segpfx else 'DS:'}{disp:04X}]"
            return s, reg, n
        base = RM16[rm]
        if mod == 1:
            disp = self.sb(p + 1)
            n += 1
        elif mod == 2:
            disp = self.sw(p + 1)
            n += 2
        else:
            disp = 0
        ds = f"{'+' if disp >= 0 else '-'}{abs(disp):X}h" if disp else ""
        return f"{segpfx + ':' if segpfx else ''}[{base}{ds}]", reg, n

    def one(self, p, names):
        start = p
        segpfx, rep = "", ""
        while True:
            op = self.b(p)
            if op in (0x26, 0x2E, 0x36, 0x3E):
                segpfx = SEG[(op >> 3) & 3]
                p += 1
            elif op in (0xF2, 0xF3):
                rep = "rep " if op == 0xF3 else "repne "
                p += 1
            else:
                break
        p += 1
        sz = lambda: p - start

        def ea(wide):
            nonlocal p
            s, reg, n = self.modrm(p, wide, segpfx)
            p += n
            return s, reg

        if op < 0x40 and (op & 7) < 6:
            mn = ALU[op >> 3]
            k = op & 7
            if k == 0 or k == 1:
                s, r = ea(k == 1)
                return f"{mn} {s}, {(R16 if k else R8)[r]}", sz()
            if k == 2 or k == 3:
                s, r = ea(k == 3)
                return f"{mn} {(R16 if k == 3 else R8)[r]}, {s}", sz()
            if k == 4:
                v = self.b(p); p += 1
                return f"{mn} al, {v:X}h", sz()
            v = self.w(p); p += 2
            return f"{mn} ax, {v:X}h", sz()
        if op < 0x40:
            t = {0x06: "push es", 0x07: "pop es", 0x0E: "push cs", 0x16: "push ss", 0x17: "pop ss",
                 0x1E: "push ds", 0x1F: "pop ds", 0x27: "daa", 0x2F: "das", 0x37: "aaa", 0x3F: "aas"}
            return t.get(op, f"db {op:02X}h"), sz()
        if 0x40 <= op < 0x60:
            return f"{['inc', 'dec', 'push', 'pop'][(op - 0x40) >> 3]} {R16[op & 7]}", sz()
        if op == 0x60: return "pusha", sz()
        if op == 0x61: return "popa", sz()
        if op == 0x68:
            v = self.w(p); p += 2
            return f"push {v:X}h", sz()
        if op == 0x6A:
            v = self.sb(p); p += 1
            return f"push {v}", sz()
        if op in (0x69, 0x6B):
            s, r = ea(True)
            if op == 0x69:
                v = self.w(p); p += 2
            else:
                v = self.sb(p); p += 1
            return f"imul {R16[r]}, {s}, {v}", sz()
        if 0x70 <= op < 0x80:
            d = self.sb(p); p += 1
            return f"{JCC[op - 0x70]} {self.seg:04X}:{(p + d) & 0xFFFF:04X}", sz()
        if op in (0x80, 0x81, 0x82, 0x83):
            s, r = ea(op & 1)
            if op == 0x81:
                v = self.w(p); p += 2
                vs = f"{v:X}h"
            else:
                v = self.sb(p) if op == 0x83 else self.b(p); p += 1
                vs = f"{v}" if op == 0x83 else f"{v:X}h"
            return f"{ALU[r]} {'word' if op & 1 else 'byte'} {s}, {vs}", sz()
        if op in (0x84, 0x85):
            s, r = ea(op & 1)
            return f"test {s}, {(R16 if op & 1 else R8)[r]}", sz()
        if op in (0x86, 0x87):
            s, r = ea(op & 1)
            return f"xchg {s}, {(R16 if op & 1 else R8)[r]}", sz()
        if 0x88 <= op <= 0x8B:
            wide = op & 1
            s, r = ea(wide)
            rr = (R16 if wide else R8)[r]
            return (f"mov {s}, {rr}" if op < 0x8A else f"mov {rr}, {s}"), sz()
        if op == 0x8C:
            s, r = ea(True)
            return f"mov {s}, {SEG[r & 3]}", sz()
        if op == 0x8D:
            s, r = ea(True)
            return f"lea {R16[r]}, {s}", sz()
        if op == 0x8E:
            s, r = ea(True)
            return f"mov {SEG[r & 3]}, {s}", sz()
        if op == 0x8F:
            s, r = ea(True)
            return f"pop {s}", sz()
        if op == 0x90: return "nop", sz()
        if 0x91 <= op <= 0x97: return f"xchg ax, {R16[op & 7]}", sz()
        t = {0x98: "cbw", 0x99: "cwd", 0x9B: "wait", 0x9C: "pushf", 0x9D: "popf", 0x9E: "sahf", 0x9F: "lahf",
             0xA4: "movsb", 0xA5: "movsw", 0xA6: "cmpsb", 0xA7: "cmpsw", 0xAA: "stosb", 0xAB: "stosw",
             0xAC: "lodsb", 0xAD: "lodsw", 0xAE: "scasb", 0xAF: "scasw", 0xC3: "ret", 0xC9: "leave",
             0xCB: "retf", 0xCC: "int3", 0xCE: "into", 0xCF: "iret", 0xD7: "xlat", 0xEC: "in al, dx",
             0xED: "in ax, dx", 0xEE: "out dx, al", 0xEF: "out dx, ax", 0xF4: "hlt", 0xF5: "cmc",
             0xF8: "clc", 0xF9: "stc", 0xFA: "cli", 0xFB: "sti", 0xFC: "cld", 0xFD: "std", 0xF0: "lock"}
        if op in t:
            return rep + t[op], sz()
        if op == 0x9A:
            o, s = self.w(p), self.w(p + 2) + 0x1000; p += 4   # сегменты в EXE относительно 1000h
            nm = names.get((s, o), "")
            return f"call far {s:04X}:{o:04X}" + (f"   ; {nm}" if nm else ""), sz()
        if 0xA0 <= op <= 0xA3:
            a = self.w(p); p += 2
            m = f"[{segpfx or 'DS'}:{a:04X}]"
            r = "al" if op % 2 == 0 else "ax"
            return (f"mov {r}, {m}" if op < 0xA2 else f"mov {m}, {r}"), sz()
        if op == 0xA8:
            v = self.b(p); p += 1
            return f"test al, {v:X}h", sz()
        if op == 0xA9:
            v = self.w(p); p += 2
            return f"test ax, {v:X}h", sz()
        if 0xB0 <= op < 0xB8:
            v = self.b(p); p += 1
            return f"mov {R8[op & 7]}, {v:X}h", sz()
        if 0xB8 <= op < 0xC0:
            v = self.w(p); p += 2
            return f"mov {R16[op & 7]}, {v:X}h", sz()
        if op in (0xC0, 0xC1, 0xD0, 0xD1, 0xD2, 0xD3):
            s, r = ea(op & 1)
            if op in (0xC0, 0xC1):
                v = self.b(p); p += 1
                c = str(v)
            else:
                c = "1" if op in (0xD0, 0xD1) else "cl"
            return f"{SHF[r]} {s}, {c}", sz()
        if op in (0xC2, 0xCA):
            v = self.w(p); p += 2
            return f"{'ret' if op == 0xC2 else 'retf'} {v:X}h", sz()
        if op in (0xC4, 0xC5):
            s, r = ea(True)
            return f"{'les' if op == 0xC4 else 'lds'} {R16[r]}, {s}", sz()
        if op in (0xC6, 0xC7):
            s, r = ea(op & 1)
            if op == 0xC7:
                v = self.w(p); p += 2
            else:
                v = self.b(p); p += 1
            return f"mov {'word' if op & 1 else 'byte'} {s}, {v:X}h", sz()
        if op == 0xC8:
            v, l = self.w(p), self.b(p + 2); p += 3
            return f"enter {v:X}h, {l}", sz()
        if op == 0xCD:
            v = self.b(p); p += 1
            return f"int {v:X}h", sz()
        if op in (0xE0, 0xE1, 0xE2, 0xE3, 0xEB):
            d = self.sb(p); p += 1
            mn = {0xE0: "loopne", 0xE1: "loope", 0xE2: "loop", 0xE3: "jcxz", 0xEB: "jmp short"}[op]
            return f"{mn} {self.seg:04X}:{(p + d) & 0xFFFF:04X}", sz()
        if op in (0xE4, 0xE5, 0xE6, 0xE7):
            v = self.b(p); p += 1
            return (f"in {'al' if op == 0xE4 else 'ax'}, {v:X}h" if op < 0xE6 else
                    f"out {v:X}h, {'al' if op == 0xE6 else 'ax'}"), sz()
        if op in (0xE8, 0xE9):
            d = self.sw(p); p += 2
            tgt = (p + d) & 0xFFFF
            nm = names.get((self.seg, tgt), "")
            return f"{'call' if op == 0xE8 else 'jmp'} {self.seg:04X}:{tgt:04X}" + (f"   ; {nm}" if nm else ""), sz()
        if op == 0xEA:
            o, s = self.w(p), self.w(p + 2) + 0x1000; p += 4
            return f"jmp far {s:04X}:{o:04X}", sz()
        if op in (0xF6, 0xF7):
            s, r = ea(op & 1)
            mn = ["test", "test", "not", "neg", "mul", "imul", "div", "idiv"][r]
            if r < 2:
                if op == 0xF7:
                    v = self.w(p); p += 2
                else:
                    v = self.b(p); p += 1
                return f"test {'word' if op & 1 else 'byte'} {s}, {v:X}h", sz()
            return f"{mn} {'word' if op & 1 else 'byte'} {s}", sz()
        if op in (0xFE, 0xFF):
            s, r = ea(op & 1)
            mn = ["inc", "dec", "call", "call far", "jmp", "jmp far", "push", "?"][r]
            return f"{mn} {'word ' if op & 1 and r < 2 else ''}{s}", sz()
        return f"db {op:02X}h", sz()


def main():
    args = sys.argv[1:]
    fm = json.load(open(os.path.join(ROOT, "docs", "function_map.json"), encoding="utf-8"))
    data = open(os.path.join(ROOT, "KB2.EXE"), "rb").read()
    names = {}
    starts = []
    for f in fm["functions"]:
        s, o = (int(x, 16) for x in f["addr"].split(":"))
        names[(s, o)] = f["known"] or f["name"]
        starts.append((s, o))
    grep, before = None, 10
    if "--grep" in args:
        i = args.index("--grep")
        grep = args[i + 1].lower()
        del args[i:i + 2]
    if "-B" in args:
        i = args.index("-B")
        before = int(args[i + 1])
        del args[i:i + 2]
    if args[0].startswith("FUN_"):
        _, s, o = args[0].split("_")
        seg, a = int(s, 16), int(o, 16)
        nxt = min((oo for ss, oo in starts if ss == seg and oo > a), default=a + 0x400)
        b = nxt
    else:
        seg, a = (int(x, 16) for x in args[0].split(":"))
        b = int(args[1].split(":")[1], 16)
    lines = Dis(data, seg, 0).run(a, b, names)
    if grep:
        idx = [i for i, l in enumerate(lines) if grep in l[2].lower()]
        shown = set()
        for i in idx:
            for j in range(max(0, i - before), i + 2):
                if j not in shown:
                    shown.add(j)
                    p, hx, t = lines[j]
                    print(f"{seg:04X}:{p:04X}  {hx:14s} {t}")
            print("    ...")
        return
    for p, hx, t in lines:
        print(f"{seg:04X}:{p:04X}  {hx:14s} {t}")


if __name__ == "__main__":
    main()
