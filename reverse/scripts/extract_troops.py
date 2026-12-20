"""Извлекает таблицу войск TTroop (25 записей по 18 байт) из KB2.EXE в JSON для resources."""
import json
import struct
import sys
from pathlib import Path

EXE_TABLE = 0x1B6A0 + 0x126
RECORD = 18
COUNT = 25

ABILITIES = {
    12: ["GROWS_BY_KILLS"],
    15: ["POISON"],
    17: ["VAMPIRIC"],
    19: ["MIN_ONE_KILL", "POISON_IMMUNE", "VAMPIRE_IMMUNE"],
    21: ["ALWAYS_MAX"],
    22: ["HALVING", "POISON_IMMUNE"],
    23: ["TRIPLE_DAMAGE", "POISON_IMMUNE"],
}


def parse(t, r):
    name = r[1:1 + min(r[0], 9)].decode("cp866")
    cost = struct.unpack_from("<H", r, 10)[0]
    moves = r[12]
    flags = r[13]
    hp = max(1, struct.unpack_from("<H", r, 14)[0])
    attack = struct.unpack_from("<H", r, 16)[0]
    return {
        "id": t,
        "name": name,
        "cost": cost,
        "moves": moves,
        "flying": bool(flags & 0x80),
        "retaliations": (flags >> 5) & 3,
        "shots": flags & 31,
        "hp": hp,
        "attack": attack,
        "shield": 6 if t == 23 else (4 if t == 24 else 0),
        "lifeWeeks": 0,
        "abilities": ABILITIES.get(t, []),
    }


def main():
    src = Path(sys.argv[1])
    dst = Path(sys.argv[2])
    data = src.read_bytes()
    if len(data) < EXE_TABLE + RECORD * COUNT:
        raise SystemExit("KB2.EXE слишком короткий")
    troops = [parse(t, data[EXE_TABLE + t * RECORD:EXE_TABLE + (t + 1) * RECORD]) for t in range(COUNT)]
    dst.write_text(json.dumps(troops, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
