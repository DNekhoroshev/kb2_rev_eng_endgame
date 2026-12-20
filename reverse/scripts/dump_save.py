#!/usr/bin/env python3
"""Дамп полей сейва KB2 (*.KB2 / KB2.DAT) по схеме docs/data_structures.md.

python scripts/dump_save.py DIMA.KB2 [DIMS.KB2 ...]
"""
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
FLAGS_DS, DATA_DS, DATA_OFF, SIZE = 0x1AAC, 0x6FE2, 2727, 27729


class Save:
    def __init__(self, path):
        self.b = Path(path).read_bytes()
        assert len(self.b) == SIZE, (path, len(self.b))

    def off(self, ds): return DATA_OFF + ds - DATA_DS
    def u8(self, ds): return self.b[self.off(ds)]
    def u16(self, ds): return struct.unpack_from('<H', self.b, self.off(ds))[0]
    def i32(self, ds): return struct.unpack_from('<i', self.b, self.off(ds))[0]

    def flag(self, ds):
        i = ds - FLAGS_DS
        return self.b[i >> 3] >> (i & 7) & 1


def troops():
    exe = (ROOT / 'KB2.EXE').read_bytes()
    out = []
    for t in range(30):
        r = exe[0x1B6A0 + 0x126 + t * 18:][:18]
        cost, mv, fl, hp, atk = struct.unpack_from('<HBBHH', r, 10)
        out.append((r[1:1 + r[0]].decode('cp866'), cost, mv, fl, hp, atk))
    return out


def stacks(s, types, counts, T):
    return ' '.join(f'{T[t][0] if t < 30 else t}x{n}' for t, n in zip(types, counts) if t < 100)


def dump(path):
    s, T = Save(path), troops()
    print(f'===== {path}')
    print('золото', s.i32(0x70DA), 'доход', s.i32(0xD17E), 'авторитет', s.i32(0xD166), '+', s.i32(0xD16A),
          'бонус урона', s.u16(0xD16E), 'P', s.u8(0xD170), 'мана', s.u8(0xD171))
    print('войско недели', s.u8(0xD172), 'недель', s.u16(0xD182), 'ед.времени', s.u8(0xD185),
          'частей карты', s.u8(0xD184), 'биты карты', [s.u8(0xD174 + i) for i in range(5)])
    print('континент', s.u8(0xD188), 'xy', s.u8(0x70A4), s.u8(0x70A5), 'открыто', s.u8(0x70EB),
          '70E9', s.u8(0x70E9), 'макс.закл', s.u8(0x70E8), 'смерчи', s.u8(0xD18A), 'смирно', s.u8(0xD189),
          'стоп-дни', s.u16(0x70E6), 'D18B', hex(s.u8(0xD18B)))
    print('заклинания', [s.u8(0xD158 + i) for i in range(14)])
    print('работники', [s.u16(0x70DE + 2 * i) for i in range(4)], 'товары', [s.u16(0x707C + 2 * i) for i in range(7)],
          'макс.цены', [s.u16(0x708A + 2 * i) for i in range(7)])
    print('хозяева', [s.u8(0x7098 + i) for i in range(5)], 'волшебник', [s.u8(0x709E + i) for i in range(5)],
          'корабль', [s.u8(0x70D4 + i) for i in range(3)], 'контракт', s.u8(0x70D8), s.u8(0x70D9))
    print('артефакты', [(hex(s.u8(0x70CC + 2 * i)), s.u8(0x70CD + 2 * i)) for i in range(4)],
          'камень', [s.u8(0x70AC + i) for i in range(3)])
    print('флаги: карты', [s.flag(0x6FC0 + i) for i in range(5)], 'свиток', [s.flag(0x6FC6 + i) for i in range(4)],
          'армия', s.flag(0x6FDC), 'корабль', s.flag(0x6FDD), 'осадная', s.flag(0x6FDE),
          'все6FC0..6FE1', ''.join(str(s.flag(a)) for a in range(0x6FC0, 0x6FE2)))
    print('-- армия героя')
    A = s.i32(0xD166) + s.i32(0xD16A)
    hp = atk = val = up = 0
    for i in range(10):
        t, n = s.u8(0xD0E0 + 3 * i), s.u16(0xD0E1 + 3 * i)
        if t >= 30:
            print(f'  {i}: - ({t},{n})')
            continue
        if t >= 25:
            r = s.b[s.off(0xCF3C + t * 18):][:18]
            cost, mv, fl, h, a = struct.unpack_from('<HBBHH', r, 10)
            nm = r[1:1 + r[0]].decode('cp866', 'replace')
        else:
            nm, cost, mv, fl, h, a = T[t]
        print(f'  {i}: {nm} x{n} hp={h} atk={a} cost={cost} шаги={mv} fl={fl:02X} | HP {n*h} ATK {n*a} лимит {A // h if h else 0}')
        hp += n * h; atk += n * a; val += n * cost; up += n * cost // 20 if t < 25 else 0
    print(f'  ИТОГО HP {hp} ATK {atk} стоимость {val} содержание/нед {up}')
    print('-- МУРЛАНТЫ', [struct.unpack_from('<HBBHH', s.b, s.off(0xCF3C + t * 18) + 10) for t in range(25, 30)])
    for c in range(1, 6):
        own = ''
        rows = []
        for k in range(1, 6):
            a = 0xC578 + c * 0x73 + k * 0x17
            o = s.u8(a + 3)
            own += str(o)
            ty, n = [s.u8(a + 4 + i) for i in range(5)], [s.u16(a + 9 + 2 * i) for i in range(5)]
            h = sum(T[t][4] * m for t, m in zip(ty, n) if t < 25)
            rows.append(f'  замок c{c}k{k} ({s.u8(a)},{s.u8(a+1)}) владелец {o} V={s.i32(a+19)} HP={h}: {stacks(s, ty, n, T)}')
        seen = sum(s.flag(FLAGS_DS + (c - 1) * 0x1104 + i) for i in range(0x1104))
        hps, alive = [], 0
        for k in range(21):
            a = 0xC86D + c * 0x165 + k * 0x11
            if s.u8(a) == 0xFF: continue
            alive += 1
            hps.append(sum(T[s.u8(a + 2 + i)][4] * s.u16(a + 7 + 2 * i) for i in range(5) if s.u8(a + 2 + i) < 25))
        print(f'-- континент {c}: разведано {seen}/4356, замки игрока {own}, армий {alive}, HP армий max {max(hps or [0])} сред {sum(hps)//max(1,len(hps))}')
        print('\n'.join(rows))


if __name__ == '__main__':
    sys.stdout.reconfigure(encoding='utf-8')
    for p in sys.argv[1:]:
        dump(p if Path(p).exists() else ROOT / p)
