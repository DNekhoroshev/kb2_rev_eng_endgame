#!/usr/bin/env python3
"""
show_func.py — печать функций из KB2.EXE.c с аннотациями.

  python scripts/show_func.py FUN_1000_20f7 [FUN_...]   тело функции; литералы-строки подписаны
  python scripts/show_func.py --grep "Дpаться"          функции, владеющие строкой с подстрокой
  python scripts/show_func.py --list 1968               список функций сегмента со строками

Требует docs/function_map.json (scripts/index_kb2.py).
Аннотации: строковые литералы своего сегмента -> /* "текст" */, известные функции -> /* Name */.
"""
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.stdout.reconfigure(encoding="utf-8")


def load():
    fm = json.load(open(os.path.join(ROOT, "docs", "function_map.json"), encoding="utf-8"))
    lines = open(os.path.join(ROOT, "KB2.EXE.c"), encoding="utf-8", errors="replace").readlines()
    return fm, lines


def main():
    fm, lines = load()
    funcs = {f["name"]: f for f in fm["functions"]}
    strs = fm["strings"]
    known = {f["name"]: f["known"] for f in fm["functions"] if f["known"]}
    args = sys.argv[1:]
    if not args:
        print(__doc__)
        return
    if args[0] == "--grep":
        pat = args[1].lower()
        for s in strs:
            if pat in s["text"].lower():
                print(f"{s['addr']}  {s['owner']}  refs={s['refs'][:4]}  «{s['text']}»")
        return
    if args[0] == "--list":
        seg = args[1].upper()
        for f in fm["functions"]:
            if f["addr"].startswith(seg):
                ss = [s["text"][:40] for s in strs if s["owner"] == f["name"]]
                print(f"{f['addr']} {f['name']} L{f['lines'][0]}-{f['lines'][1]} "
                      f"({f['lines'][1]-f['lines'][0]}) {f['known'] or ''} {ss[:3]}")
        return
    for name in args:
        f = funcs[name]
        seg = f["addr"][:4]
        bymap = {}
        for s in strs:
            if s["kind"] == "code" and s["addr"].startswith(seg):
                bymap[int(s["addr"][5:], 16)] = s["text"]
        print(f"// ===== {name} [{f['addr']}] lines {f['lines']} known={f['known']} callers={f['callers'][:8]}")
        for l in lines[f["lines"][0] - 1:f["lines"][1]]:
            l = l.rstrip("\n")
            notes = []
            for m in re.finditer(r"\b0x([0-9a-f]+)\b", l):
                v = int(m.group(1), 16)
                if v in bymap and re.search(r"0x%x\s*,\s*0x[0-9a-f]{4}\)" % v, l):
                    notes.append('"' + bymap[v][:50] + '"')
            for m in re.finditer(r"FUN_[0-9a-f]{4}_[0-9a-f]{4}", l):
                if m.group(0) in known:
                    notes.append(known[m.group(0)])
            print(l + (("   /* " + "; ".join(notes) + " */") if notes else ""))


if __name__ == "__main__":
    main()
