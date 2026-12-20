#!/usr/bin/env python3
"""Проверка схемы Мальгримии (22x22 блока по 3x3 клетки): размеры и достижимость объектов по этапам."""
import sys
from collections import deque
from pathlib import Path

G = (Path(__file__).resolve().parent.parent / 'docs/maps/malgrimia_scheme.txt').read_text('utf-8').split()
FREE, OBJ = '.:=xS', '1234ABCd*'


def reach(extra):
    sy = next(y for y, r in enumerate(G) if 'S' in r); sx = G[sy].index('S')
    seen, q, found = {(sx, sy)}, deque([(sx, sy)]), set()
    while q:
        x, y = q.popleft()
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            p = (x + dx, y + dy)
            if not (0 <= p[0] < 22 and 0 <= p[1] < 22) or p in seen: continue
            c = G[p[1]][p[0]]
            if c in '1234C' and dy != -1: continue      # ворота — только с юга
            if c in OBJ: found.add(f'{c}@{p[0]},{p[1]}' if c == 'd' else c)
            if c in FREE + extra or c in 'ABd*':
                seen.add(p); q.append(p)
    return found


assert len(G) == 22 and all(len(r) == 22 for r in G), [(i, len(r)) for i, r in enumerate(G) if len(r) != 22]
sys.stdout.reconfigure(encoding='utf-8')
for label, e in (('старт', ''), ('взят G1 (a)', 'a'), ('взяты G1+G2 (a,b)', 'ab'), ('3 печати (a,b,G)', 'abG'),
                 ('работники, без ворот', '~^T'), ('работники + печати', 'abG~^T')):
    print(f'{label:24s}', sorted(reach(e)))
