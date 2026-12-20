#!/usr/bin/env python3
"""Полная раскладка сейва KB2: (DS, длина, поле). Печатает смещения в файле и проверяет покрытие без дыр/наложений.

python scripts/save_layout.py [файл.KB2]   — с файлом дополнительно печатает сырые байты коротких полей
"""
import sys
from dump_save import DATA_DS, DATA_OFF, SIZE, Save

L = [
    (0x6FE2, 50, 'visitedCastles {c,k}x25'), (0x7014, 2, '? (всегда 0)'),
    (0x7016, 50, 'visitedTowns {c,k}x25'), (0x7048, 2, '? (всегда 0)'),
    (0x704A, 50, 'contractQueue {c,k}x25'), (0x707C, 14, 'goods word x7'), (0x708A, 14, 'goodsMaxPrice word x7'),
    (0x7098, 5, 'hostState byte x5'), (0x709D, 1, '?'), (0x709E, 5, 'wizardLevel byte x5'), (0x70A3, 1, '?'),
    (0x70A4, 1, 'heroX'), (0x70A5, 1, 'heroY'), (0x70A6, 3, 'ritualSpellPlace {c,x,y}; 100 = нет'),
    (0x70A9, 2, 'ritualSpellId word 0..7'), (0x70AB, 1, '?'), (0x70AC, 3, 'ritualStone {c,x,y}'),
    (0x70AF, 5, '?'), (0x70B4, 5, 'spellGuard types x5'), (0x70B9, 10, 'spellGuard counts word x5'), (0x70C3, 1, '?'),
    (0x70C4, 8, 'stoneColors byte x8'), (0x70CC, 8, 'artifacts {tile,owned}x4'), (0x70D4, 3, 'ship {x,y,c}'),
    (0x70D7, 1, 'shipFacing'), (0x70D8, 2, 'activeContract {c,k}; c=100 нет'), (0x70DA, 4, 'gold longint'),
    (0x70DE, 8, 'workers word x4: плотники, лесорубы, камнетесы, землекопы'), (0x70E6, 2, 'timeStopDays word'),
    (0x70E8, 1, 'maxSpells'), (0x70E9, 1, 'difficultyCode (3 = «Игра»)'), (0x70EA, 1, 'maxContinentVisited'),
    (0x70EB, 1, 'openedContinents'), (0x70EC, 1, 'звук? (пишется 1)'), (0x70ED, 1, '?'),
    (0x70EE, 5 * 66 * 66, 'map[c][x][y]'), (0xC602, 5 * 115, 'castles 5x5x23'), (0xC841, 1, '?'),
    (0xC842, 200, 'towns 5x5x8'), (0xC90A, 200, 'dwellings 5x8x5'), (0xC9D2, 1785, 'mapArmies 5x21x17'), (0xD0CB, 1, '?'),
    (0xD0CC, 20, 'portals 5x2x{x,y}'), (0xD0E0, 30, 'heroArmy {type,word count}x10'),
    (0xD0FE, 90, 'murlants TTroop x5'), (0xD158, 14, 'spells byte x14'), (0xD166, 4, 'authority longint'),
    (0xD16A, 4, 'tempAuthority longint'), (0xD16E, 2, 'damageBonus word'), (0xD170, 1, 'magicPower'),
    (0xD171, 1, 'mana'), (0xD172, 1, 'troopOfWeek'), (0xD173, 1, '?'), (0xD174, 5, 'hostFlags: бит0 знаком, бит1 часть карты'),
    (0xD179, 5, '?'), (0xD17E, 4, 'income longint'), (0xD182, 2, 'weeksLeft word'), (0xD184, 1, 'mapParts'),
    (0xD185, 1, 'dayPoints'), (0xD186, 2, '? (пишет загрузчик)'), (0xD188, 1, 'continent 1..5'),
    (0xD189, 1, 'freezeSteps'), (0xD18A, 1, 'tornadoes'), (0xD18B, 1, 'tileUnderShip'),
]


def main():
    sys.stdout.reconfigure(encoding='utf-8')
    s = Save(sys.argv[1]) if len(sys.argv) > 1 else None
    pos = DATA_DS
    for ds, n, name in L:
        assert ds == pos, f'дыра/наложение: {ds:04X} != {pos:04X}'
        o = DATA_OFF + ds - DATA_DS
        raw = s.b[o:o + n].hex(' ') if s and n <= 30 else ''
        print(f'{ds:04X}  {o:>5d} 0x{o:04X}  {n:>5d}  {name}  {raw}')
        pos += n
    assert DATA_OFF + pos - DATA_DS == SIZE, (hex(pos), SIZE)
    print('покрытие полное:', DATA_OFF, '..', SIZE)


if __name__ == '__main__':
    main()
