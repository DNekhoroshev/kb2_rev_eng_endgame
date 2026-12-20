#!/usr/bin/env python3
"""Симулятор боя по формулам docs/game_mechanics.md §4 — подбор баланса Мальгримии.

python scripts/balance_sim.py [число_боёв]      (по умолчанию 400, сиды фиксированы)

Упрощения: обе стороны управляются жадным ИИ; заклинания НЕ применяются (это запас игрока);
вражеский летун долетает и атакует за ход, свой тратит ход на перелёт; войско недели не учитывается.
"""
import random
import sys
from dump_save import troops

T = {i: dict(name=n, cost=c, mv=m, fly=f >> 7, ret=(f >> 5) & 3, shots=f & 31, hp=h, atk=a)
     for i, (n, c, m, f, h, a) in enumerate(troops())}
# --- новые отряды Мальгримии
T[30] = dict(name='НАЯДЫ', cost=4500, mv=3, fly=0, ret=1, shots=12, hp=350, atk=150)
T[31] = dict(name='ТРИТОНЫ', cost=8000, mv=2, fly=0, ret=2, shots=0, hp=700, atk=260)
T[32] = dict(name='МОРОКИ', cost=7500, mv=2, fly=1, ret=1, shots=0, hp=450, atk=220)
T[33] = dict(name='КРАКЕНЫ', cost=14000, mv=1, fly=0, ret=3, shots=0, hp=1500, atk=420)
UNDIN = 40
DRAGON, CYCLOP, GHOST, SNAKE, VAMP, KNIGHT, DINO, DEMON = 23, 24, 12, 15, 17, 19, 21, 22
INVULN = {DRAGON: 6, CYCLOP: 4, UNDIN: 1}


class Stack:
    __slots__ = ('t', 'u', 'H', 'n0', 'x', 'y', 'side', 'shots', 'ret', 'bound')

    def __init__(s, t, n, side, u=None):
        s.t, s.u, s.side = t, u or T[t], side
        s.H, s.n0, s.shots, s.ret, s.bound = n * s.u['hp'], n, s.u['shots'], 0, False

    @property
    def n(s): return -(-s.H // s.u['hp'])

    @property
    def power(s): return s.n * s.u['atk'] * (3 if s.t == DRAGON else 1)


def damage(R, a, d, inv, bonus):
    n, base = a.n, a.n * a.u['atk']
    if a.t == DINO: dmg = base
    else: dmg = base // 3 + R.randrange(max(1, (2 * base // 3) % 65536)) + bonus
    if a.t == DRAGON: dmg *= 3
    if a.t == SNAKE and d.t not in (KNIGHT, DEMON, DRAGON, UNDIN): dmg = max(dmg, n * d.u['hp'])
    if a.t == KNIGHT and d.t != UNDIN: dmg = max(dmg, d.u['hp'])
    if a.t == DEMON and R.randrange(10) > 5: dmg = max(dmg, d.H // 2)
    if d.t in INVULN and inv.get(d.t, 0) < INVULN[d.t]:
        inv[d.t] = inv.get(d.t, 0) + 1
        shielded = True
    else: shielded = False
    if a.t == GHOST: a.H += dmg
    if a.t == VAMP and d.t != KNIGHT: a.H = min(a.H + dmg, max(a.H, a.n0 * a.u['hp']))
    if shielded: dmg = 0
    d.H = max(0, d.H - dmg)


def battle(R, hero, foe, bonus=0, tide=False, max_rounds=200):
    """hero, foe — списки Stack; меняет их на месте. True — победа героя."""
    front, reserve = hero[:5], hero[5:]
    for i, s in enumerate(front): s.x, s.y = 0, i
    for i, s in enumerate(foe): s.x, s.y = 5, i
    for s in hero + foe: s.shots, s.bound, s.n0 = s.u['shots'], False, s.n
    inv = {}
    side = R.randrange(2)
    for turn in range(max_rounds * 2):
        me, op = (front, foe) if side == 0 else (foe, front)
        occ = {(s.x, s.y) for s in front + foe if s.H > 0}
        if side == 0:
            while reserve and sum(s.H > 0 for s in front) < 5:
                free = [(0, y) for y in range(5) if (0, y) not in occ]
                if not free: break
                s = reserve.pop(0); s.x, s.y = free[0]; occ.add(free[0]); front.append(s)
        elif tide and turn // 2 % 5 == 4 and any(s.t == UNDIN and s.H > 0 for s in foe):
            for s in front: s.H -= s.H // 10
        for s in me: s.ret = s.u['ret']
        for s in sorted(me, key=lambda q: -q.power):
            if s.H <= 0: continue
            if s.bound: s.bound = False; continue
            alive = [o for o in op if o.H > 0]
            if not alive: break
            same = [o for o in alive if o.t == s.t] if side else []
            sh = [o for o in alive if o.shots > 0] if side else []
            tgt = max(same or sh or alive, key=lambda o: o.power)
            if s.shots > 0:
                s.shots -= 1; damage(R, s, tgt, inv, bonus); continue
            hit = None
            if s.u['fly'] and not side and max(abs(tgt.x - s.x), abs(tgt.y - s.y)) != 1:
                cells = [(tgt.x + dx, tgt.y + dy) for dx in (-1, 0, 1) for dy in (-1, 0, 1)
                         if 0 <= tgt.x + dx < 6 and 0 <= tgt.y + dy < 5 and (tgt.x + dx, tgt.y + dy) not in occ]
                if cells:
                    occ.discard((s.x, s.y)); s.x, s.y = cells[0]; occ.add(cells[0])
                continue
            if s.u['fly']: hit = tgt
            else:
                for _ in range(s.u['mv']):
                    near = [o for o in alive if max(abs(o.x - s.x), abs(o.y - s.y)) == 1]
                    if near: hit = tgt if tgt in near else max(near, key=lambda o: o.power); break
                    dist = lambda p: max(abs(tgt.x - p[0]), abs(tgt.y - p[1]))
                    cells = [(s.x + dx, s.y + dy) for dx in (-1, 0, 1) for dy in (-1, 0, 1)
                             if 0 <= s.x + dx < 6 and 0 <= s.y + dy < 5 and (s.x + dx, s.y + dy) not in occ]
                    if not cells: break
                    b = min(cells, key=dist)
                    if dist(b) >= dist((s.x, s.y)): break
                    occ.discard((s.x, s.y)); s.x, s.y = b; occ.add(b)
            if hit:
                damage(R, s, hit, inv, bonus)
                if hit.H > 0 and s.t == 33 and hit.t != UNDIN: hit.bound = True
                if hit.H > 0 and hit.ret > 0 and s.t != 32:
                    hit.ret -= 1; damage(R, hit, s, inv, bonus)
        if not any(s.H > 0 for s in foe): return True
        if not any(s.H > 0 for s in front) and not reserve: return False
        side ^= 1
    return False


def garrison(A0, parts):
    """parts: [(type, доля A0)] → стеки; count = max(1, доля·A0 div hp)."""
    out = []
    for t, q in parts:
        if t == UNDIN:
            out.append(Stack(UNDIN, 1, 1, dict(name='УНДИН', cost=0, mv=1, fly=0, ret=3, shots=0,
                                              hp=int(q * A0), atk=int(0.45 * A0))))
        else: out.append(Stack(t, max(1, int(q * A0) // T[t]['hp']), 1))
    return out


def army(spec): return [Stack(t, n, 0) for t, n in spec]


def cap(A, types, k): return [(t, max(1, int(A * k) // T[t]['hp'])) for t in types]


HEROES = {  # имя: (A0, бонус D16E, армия)
    'DIMA.KB2 как есть': (21301, 500, [(23, 20), (18, 144), (20, 40), (5, 453), (10, 252)]),
    'ранний (A=30000, 5 ст. x 70%)': (30000, 500, cap(30000, (23, 24, 20, 21, 18), .7)),
    'расчётный (A=41000, 5+2 x 85%)': (41000, 1000, cap(41000, (23, 24, 20, 21, 18, 22, 19), .85)),
    'максимум (A=60000, 5+5 x 95%)': (60000, 1500, cap(60000, (23, 24, 20, 21, 22, 18, 19, 16, 17, 10), .95)),
}
CAL = {  # реальные гарнизоны из DIMA.KB2 (калибровка)
    'c3k1 (117k HP)': [(23, 60), (9, 754), (24, 20), (24, 20), (9, 890)],
    'c4k1 (179k HP)': [(23, 80), (24, 46), (7, 1038), (14, 230), (24, 42)],
    'c5k2 (183k HP)': [(19, 405), (15, 427), (24, 71), (18, 23), (10, 780)],
    'c5k1 (300k HP)': [(23, 100), (14, 388), (24, 212), (18, 98), (21, 50)],
}
FORTS = {  # доли A0 по HP
    'G1 Причальный острог': [(7, .5), (13, .5), (19, .5), (16, .5), (30, .4)],
    'G2 Костяной брод': [(12, .6), (17, .7), (7, .6), (30, .7), (32, .6)],
    'G3 Чёрный бор': [(10, .7), (20, .7), (14, .7), (32, .75), (31, .75)],
    'G4 Глухая вершина': [(24, .75), (18, .7), (31, .85), (22, .75), (33, .85)],
}
BOSS = [
    ('T1 Внешняя стража', [(31, .5), (30, .45), (19, .45), (16, .45), (30, .3)], False),
    ('T2 Стража глубин', [(33, .6), (32, .5), (31, .5), (30, .45), (32, .3)], False),
    ('T3 Ундин', [(33, .5), (UNDIN, 1.8), (32, .45), (31, .45), (30, .4)], True),
]


def total(army_): return sum(s.H for s in army_)


def trial(spec, bonus, foes, N, tide=False, seed=1993):
    R, win, left = random.Random(seed), 0, 0.0
    for _ in range(N):
        h = army(spec); h0 = total(h)
        ok = True
        for mk, td in foes:
            h = [s for s in h if s.H > 0]
            if not battle(R, h, mk(), bonus, td): ok = False; break
        if ok: win += 1; left += total(h) / h0
    return 100 * win / N, 100 * left / win if win else 0


def show_garrisons(A0):
    print(f'\n=== Гарнизоны при A0 = {A0}')
    for f, g in list(FORTS.items()) + [(f, g) for f, g, _ in BOSS]:
        st = garrison(A0, g)
        v = sum(s.n * s.u['cost'] for s in st)
        print(f"  {f}: HP {total(st)}, V {v}, добыча {v // 2}: " + ', '.join(f"{s.u['name']} x{s.n}" + (f" (HP {s.H}, удар {s.u['atk']})" if s.t == UNDIN else '') for s in st))


def main():
    sys.stdout.reconfigure(encoding='utf-8')
    N = int(sys.argv[1]) if len(sys.argv) > 1 else 400
    show_garrisons(21301); show_garrisons(41000)
    for name, (A0, bonus, spec) in HEROES.items():
        hp = sum(T[t]['hp'] * n for t, n in spec)
        print(f'\n### {name}: HP {hp} = {hp / A0:.1f}·A0')
        row = lambda lab, r, f: print(f'  {lab:24s} HP {f:>7d} ({f / A0:4.1f}·A0)  побед {r[0]:5.1f}%  остаток армии {r[1]:4.0f}%')
        for c, g in CAL.items():
            row(c, trial(spec, bonus, [(lambda g=g: [Stack(t, n, 1) for t, n in g], False)], N),
                sum(T[t]['hp'] * n for t, n in g))
        for f, g in FORTS.items():
            row(f, trial(spec, bonus, [(lambda g=g: garrison(A0, g), False)], N), total(garrison(A0, g)))
        for f, g, td in BOSS:
            row(f, trial(spec, bonus, [(lambda g=g: garrison(A0, g), td)], N), total(garrison(A0, g)))
        row('Тёмный замок T1+T2+T3', trial(spec, bonus, [(lambda g=g: garrison(A0, g), td) for _, g, td in BOSS], N),
            sum(total(garrison(A0, g)) for _, g, _ in BOSS))


if __name__ == '__main__':
    main()
