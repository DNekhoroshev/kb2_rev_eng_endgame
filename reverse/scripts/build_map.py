#!/usr/bin/env python3
"""docs/maps/malgrimia_scheme.txt (22x22 блока) -> campaign/malgrimia/map.json (66x66, строки по Y)."""
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
if not (ROOT / 'docs').is_dir():
    ROOT = ROOT.parent
OUT = ROOT / 'game/kb2-campaign/src/main/resources/campaign/malgrimia/map.json'
G = (ROOT / 'docs/maps/malgrimia_scheme.txt').read_text('utf-8').split()
TERRAIN = {'~': '~', '^': '^', 'T': 'T', ':': ':', '#': '#', '.': '.'}
# закрытые мосты ('a','b') — омут, который не замостить плотникам; врата ('G') — заперты тремя Печатями
LOCKED = {'a': 'a', 'b': 'b', 'G': 'G'}

rows = [''.join((TERRAIN if G[y // 3][x // 3] in TERRAIN else LOCKED).get(G[y // 3][x // 3], '.')
                for x in range(66)) for y in range(66)]


def at(ch):
    return [(3 * bx + 1, 3 * by + 1) for by, r in enumerate(G) for bx, c in enumerate(r) if c == ch]


def block_cells(ch):
    return [(3 * bx + dx, 3 * by + dy)
            for by, r in enumerate(G) for bx, c in enumerate(r) if c == ch
            for dy in range(3) for dx in range(3)]


def one(ch):
    (p,) = at(ch)
    return p


def obj(kind, ident, pos, **extra):
    return dict(type=kind, id=ident, x=pos[0], y=pos[1], **extra)


objects = []
effects = {'1': [{'openGate': 'a'}],
           '2': [{'grantSeal': 'bone'}, {'openGate': 'b'}],
           '3': [{'grantSeal': 'forest'}],
           '4': [{'grantSeal': 'stone'}]}
for ch, eff in effects.items():
    objects.append(obj('fortress', 'G' + ch, one(ch), onCapture=eff))
objects.append(obj('castle', 'C', one('C')))


def shore_one(ch):
    """Город на берегу: клетка блока, соседняя с водой (ближайшая к центру блока)."""
    cx, cy = one(ch)

    def water(x, y):
        return 0 <= x < 66 and 0 <= y < 66 and G[y // 3][x // 3] == '~'

    coastal = [p for p in block_cells(ch)
               if any(water(p[0] + dx, p[1] + dy) for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)))]
    assert coastal, f'город {ch} не стоит на берегу'
    return min(coastal, key=lambda p: (abs(p[0] - cx) + abs(p[1] - cy), abs(p[1] - cy), p[0], p[1]))


# [НОВОЕ] запас работников города (плотники, лесорубы, землекопы, камнетесы) и разброс цен рынка по 7 товарам (20..80)
objects.append(obj('town', 'A', shore_one('A'), title='Причальный город',
                   workers=[2, 2, 2, 1], marketSpread=[20, 30, 40, 50, 60, 70, 80]))
objects.append(obj('town', 'B', shore_one('B'), title='Город за бродом',
                   workers=[1, 3, 1, 2], marketSpread=[80, 70, 60, 50, 40, 30, 20]))
dwellings = {(19, 58): 30, (7, 37): 19, (10, 10): 24, (52, 37): 31, (43, 46): 32}
assert sorted(at('d')) == sorted(dwellings)
for (p, troop) in dwellings.items():
    objects.append(obj('dwelling', f'd{troop}', p, troop=troop))
objects.append(obj('treasure', 'T', one('*'), authority=1000, resurrections=3))
# ловушки: западный ход - водоворот, восточный - засада, тупик у замка - обвал
traps = sorted(at('x'), key=lambda p: (-p[1], p[0]))
for kind, p in zip(('whirlpool', 'ambush', 'rockfall'), traps):
    objects.append(dict(type='trap', id=kind, x=p[0], y=p[1], kind=kind))
for ident, ch in (('a', 'a'), ('b', 'b'), ('G', 'G')):
    objects.append(obj('gate', ident, at(ch)[0], cells=[list(p) for p in block_cells(ch)]))

start = one('S')
data = dict(id='malgrimia', width=66, height=66,
            legend={'~': '3F', '^': '5F', 'T': '4F', ':': '2F', '.': '00', '#': '90',
                    'a': '93', 'b': '93', 'G': '91'},
            start=dict(x=start[0], y=start[1]), rows=rows, objects=objects)
OUT.parent.mkdir(parents=True, exist_ok=True)
OUT.write_text(json.dumps(data, ensure_ascii=False, indent=1), 'utf-8')
print('objects', len(objects), '->', OUT)
