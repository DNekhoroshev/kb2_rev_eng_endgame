#!/usr/bin/env python3
"""
ds_xref.py — перекрёстные ссылки на переменные сегмента данных (DS) в KB2.EXE.c.

  python scripts/ds_xref.py                 сводка: адрес, тип, кол-во функций (R/W)
  python scripts/ds_xref.py 70da d17e       где используются конкретные адреса
  python scripts/ds_xref.py --init 0 0x40   hex-дамп инициализированных данных DS (из KB2.EXE)
  python scripts/ds_xref.py --json          записать docs/ds_xref.json

Распознаются прямые обращения `*(type *)0xADDR` и индексные `... + 0xADDR)` / `+ -0xNNNN)`
(отрицательные смещения переводятся в 16-бит: -0x2f20 -> 0xD0E0).
"""
import json
import os
import re
import sys
from collections import defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.stdout.reconfigure(encoding="utf-8")
DIRECT = re.compile(r"\*\((\w+) \*\)(0x[0-9a-f]+)\b(\s*[-+*/|&^]?=(?!=))?")
INDEXED = re.compile(r"\+ (-?0x[0-9a-f]+)\)")


def scan():
    fm = json.load(open(os.path.join(ROOT, "docs", "function_map.json"), encoding="utf-8"))
    lines = open(os.path.join(ROOT, "KB2.EXE.c"), encoding="utf-8", errors="replace").readlines()
    refs = defaultdict(lambda: {"types": set(), "r": set(), "w": set(), "idx": set()})
    for f in fm["functions"]:
        if f["class"] != "game":
            continue
        a, b = f["lines"]
        for l in lines[a - 1:b]:
            for m in DIRECT.finditer(l):
                addr = int(m.group(2), 16)
                if addr < 0x40:
                    continue
                r = refs[addr]
                r["types"].add(m.group(1))
                (r["w"] if m.group(3) else r["r"]).add(f["name"])
            for m in INDEXED.finditer(l):
                v = int(m.group(1), 16) & 0xFFFF
                if v >= 0x40:
                    refs[v]["idx"].add(f["name"])
    return refs


def main():
    args = sys.argv[1:]
    if args and args[0] == "--init":
        exe = open(os.path.join(ROOT, "KB2.EXE"), "rb").read()
        base = 0x1DD0 + (0x298D - 0x1000) * 16
        lo, hi = int(args[1], 0), int(args[2], 0)
        for o in range(lo, hi, 16):
            chunk = exe[base + o:base + min(o + 16, hi)]
            words = " ".join(f"{int.from_bytes(chunk[i:i+2], 'little'):5d}" for i in range(0, len(chunk) - 1, 2))
            print(f"DS:{o:04X}  {chunk.hex(' ')}  | {words}")
        return
    refs = scan()
    if args and args[0] == "--json":
        out = {f"{k:04X}": {"types": sorted(v["types"]), "read": sorted(v["r"]), "write": sorted(v["w"]),
                            "indexed": sorted(v["idx"])} for k, v in sorted(refs.items())}
        json.dump(out, open(os.path.join(ROOT, "docs", "ds_xref.json"), "w", encoding="utf-8"), indent=1)
        print(f"{len(out)} addresses -> docs/ds_xref.json")
        return
    if args:
        for a in args:
            k = int(a, 16)
            v = refs.get(k)
            if not v:
                print(f"{k:04X}: нет")
                continue
            print(f"{k:04X} {sorted(v['types'])}\n  R: {sorted(v['r'])}\n  W: {sorted(v['w'])}\n  idx: {sorted(v['idx'])}")
        return
    for k, v in sorted(refs.items()):
        print(f"{k:04X} {','.join(sorted(v['types'])):22s} R{len(v['r']):2d} W{len(v['w']):2d} I{len(v['idx']):2d}")


if __name__ == "__main__":
    main()
