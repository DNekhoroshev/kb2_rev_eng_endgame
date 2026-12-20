#!/usr/bin/env python3
"""
index_kb2.py — индексатор декомпилята KB2.EXE.c (Ghidra, Borland Pascal 6.0, real mode).

Что делает:
  1. Находит все функции в KB2.EXE.c с границами строк (start/end line), сигнатурой,
     сегментом:смещением и линейным адресом.
  2. Читает strings_cp866.txt и привязывает строки к функциям:
       linear = file_offset - 0x1DD0      (0x0000 == 1000:0000)
     Borland кладёт строковые литералы процедуры непосредственно ПЕРЕД её кодом
     в том же кодовом сегменте, а в вызовах Ghidra они видны как пара
     (смещение_в_сегменте, сегмент).  Поэтому строка привязывается к первой функции
     сегмента с адресом > linear и проверяется наличием литерала смещения в теле.
     Строки сегмента данных (DS=298d) ищутся как литералы рядом с unaff_DS.
  3. Дополнительно сканирует KB2.EXE и находит ShortString-константы, которых нет
     в strings_cp866.txt (например имена *.PIC), если на них есть ссылка из кода.
  4. Делит сегменты на рантайм Borland (System/Crt/Dos/Printer) и игровую логику.
  5. Пишет docs/function_map.md и docs/function_map.json.

Запуск:  python scripts/index_kb2.py  [--src KB2.EXE.c] [--strings strings_cp866.txt]
"""
import argparse
import json
import os
import re
import struct
import sys
from collections import defaultdict

HDR = 0x1DD0          # размер MZ-заголовка KB2.EXE
DS_SEG = 0x298D       # сегмент данных (из DAT_298d_xxxx)

# ---------------------------------------------------------------------------
# Классификация сегментов (подтверждено вручную, см. docs/function_map.md)
# ---------------------------------------------------------------------------
SEGMENTS = {
    0x1000: ("KB2 (main program)", "game",
             "Главная программа: инициализация, загрузка/сохранение, главный цикл, события"),
    0x1479: ("Unit A (game)", "game", "Игровой модуль"),
    0x15FF: ("Unit B (game)", "game", "Игровой модуль"),
    0x1968: ("Unit C (game)", "game",
             "Игровой модуль; инициализация (1968_5468) выделяет буферы спрайтов и задаёт имена *.PIC"),
    0x1ECA: ("Printer (BP RTL)", "runtime",
             "Стандартный модуль Printer: init = Assign(Lst)/Rewrite + IOCTL"),
    0x1ECE: ("Unit D (game UI)", "game", "Игровой модуль: окна, рамки, меню"),
    0x2509: ("Unit Sound (game)", "game", "Мелодии через Crt.Sound/Delay/NoSound, ожидание клавиши"),
    0x2549: ("Unit EGA (game gfx)", "game",
             "Собственная графика EGA 640x350x16: загрузка файлов (INT21), вывод PIC/тайлов/текста через порты 3C4h"),
    0x25EF: ("Unit MapGen (game)", "game", "Генерация/расстановка объектов на картах 66x66"),
    0x2821: ("Crt (BP RTL)", "runtime", "Стандартный модуль Crt: Delay, Sound, NoSound, KeyPressed, ReadKey ..."),
    0x2883: ("Dos (BP RTL)", "runtime", "Стандартный модуль Dos: FindFirst/FindNext (список *.KB2)"),
    0x288B: ("System (BP RTL)", "runtime", "Стандартный модуль System: строки, память, Random, I/O, RTE"),
}

# Функции, назначение которых установлено при разборе (имя, комментарий)
KNOWN = {
    # --- System
    "FUN_288b_028a": ("GetMem", "выделение памяти в куче (size) -> far ptr"),
    "FUN_288b_0aeb": ("StrStore", "s := const, (maxlen, dst, dstSeg, src, srcSeg)"),
    "FUN_288b_0dcf": ("Random", "Random(n)"),
    "FUN_288b_0ff4": ("FillChar", "FillChar(dst, count, value)"),
    "FUN_288b_0f54": ("Str(Long:w)", "Str(value:width, s) — число в строку (предположительно)"),
    "FUN_288b_0116": ("Halt", "завершение программы (предположительно)"),
    # --- Crt
    "FUN_2821_02a8": ("Crt.Delay", "Delay(ms)"),
    "FUN_2821_02d4": ("Crt.Sound", "Sound(Hz)"),
    "FUN_2821_0301": ("Crt.NoSound", "NoSound"),
    # --- Dos
    "FUN_2883_0000": ("Dos.FindFirst", "FindFirst(path, attr, sr)"),
    "FUN_2883_003e": ("Dos.FindNext", "FindNext(sr)"),
    # --- EGA unit
    "FUN_2549_0007": ("KbHit", "INT16h: есть ли клавиша"),
    "FUN_2549_0016": ("SetVideoMode/Page", "INT10h"),
    "FUN_2549_0024": ("LoadScreenPIC", "полноэкранная картинка: имя в DS:1A74, 4 плоскости RLE"),
    "FUN_2549_00b0": ("DrawText8x8", "вывод ShortString шрифтом KB2.FNT (DS:0F68), (str, row, col, inverse)"),
    "FUN_2549_015a": ("ClearRect", "заливка прямоугольника 0"),
    "FUN_2549_0209": ("DrawTileComposite", "тайл 96x60: фон + спрайт с прозрачным цветом 10"),
    "FUN_2549_01a3": ("DrawTile", "непрозрачный тайл 96x60 по коду (bank<<4|idx) в позицию экрана"),
    "FUN_2549_065c": ("ViewportOrigin", "указатель на левый верхний тайл окна 5x5 вокруг героя (DS:70A4/70A5)"),
    "FUN_2549_0698": ("MoveMapEnemies", "перемещение блуждающих армий (коды тайлов 05h/1Ch) к герою"),
    "FUN_2549_0911": ("LoadArmySprite", "чтение спрайта войска из ARMYn.PIC (имя DS:1A82) в буфер DS:1790"),
    "FUN_2549_096f": ("DrawLine", "линия через Graphics Controller 3CEh (color, x1, y1, x2, y2)"),
    "FUN_2549_057f": ("LoadFile", "open/lseek/read/close: весь файл в буфер (name, far ptr)"),
    "FUN_2549_05d8": ("SaveFile", "create/write/close (name, far ptr)"),
    "FUN_2549_0634": ("CopySprite", "копирование блока из буфера спрайтов (dst, src, size, di, si)"),
    # --- Sound unit
    "FUN_2509_0000": ("PlayMelody", "мелодия по номеру через Sound/Delay"),
    "FUN_2509_0400": ("WaitKey", "INT16h ожидание клавиши, возвращает скан-код"),
    # --- MapGen
    "FUN_25ef_0000": ("ClearWorld", "FillChar флагов карт (DS:1AAC, 0x5514) и массивов 0x6FE2/0x7016"),
    "FUN_25ef_0030": ("PlaceRandom", "случайная пустая клетка 1..64 на континенте и запись объекта"),
    # --- main
    "FUN_1000_001a": ("InitNames", "имена KB2.DAT/KB2.FNT/MONEY.PIC, начальные переменные"),
    "FUN_1000_0085": ("ShowTitle", "TITL.PIC, загрузка KB2.FNT и MONEY.PIC"),
    "FUN_1000_00e8": ("LoadSprites", "загрузка SUBJECT1/2, DESERT, WATER, WOOD, MOUNTAIN, ENEMY"),
    "FUN_1000_0229": ("SaveGame", "упаковка 21814 флагов в биты + 25002 байта DS:6FE2 -> файл"),
    "FUN_1000_02ab": ("LoadGame", "чтение *.KB2/KB2.DAT и распаковка"),
    "FUN_1000_20f7": ("ShowStatus", "экран STATUS.PIC: авторитет, золото, доход, расходы на армию, магия"),
    "FUN_15ff_0000": ("SetVideoMode", "INT10h AX=0010h (EGA 640x350) / AX=0002h (текст)"),
    "FUN_1ece_0000": ("DrawFrame", "ClearRect + 4 линии рамки цветом 15"),
    # --- Фаза 2 (docs/game_mechanics.md)
    "FUN_288b_09a8": ("LongMul", "DX:AX * BX:CX -> DX:AX (регистровые аргументы теряются в Ghidra)"),
    "FUN_288b_09e5": ("LongDivMod", "DX:AX / BX:CX -> частное DX:AX, остаток BX:CX"),
    "FUN_288b_0a8b": ("LongShr", "DX:AX >> CL"),
    "FUN_288b_0aae": ("LongShl", "DX:AX << CL"),
    "FUN_288b_0e64": ("Randomize", "инициализация ГСЧ"),
    "FUN_1000_0445": ("NewGame", "выбор сложности 0..3, генерация мира, сохранение"),
    "FUN_1000_08cc": ("MainMenu", "новая игра / прежняя / с диска"),
    "FUN_1000_0f44": ("OpenChest", "сундук: волшебство/заклинание/жалование/золото"),
    "FUN_1000_119b": ("UsePortal", "парные порталы 0Bh (DS:D0CC)"),
    "FUN_1000_12d9": ("MeetArmy", "встреча с блуждающей армией (код 05h)"),
    "FUN_1000_14d9": ("UseWorker", "работа работника в соседней клетке"),
    "FUN_1000_1c0b": ("WorkersMenu", "меню работников (плотники/лесорубы/землекопы/камнетесы)"),
    "FUN_1000_2e07": ("WeeklyEnemyRespawn", "еженедельное пополнение вражеских армий"),
    "FUN_1000_2fe7": ("WeeklyCastleRevolt", "пустые замки игрока возвращаются врагу"),
    "FUN_1000_31bc": ("WeeklyRitualStone", "выбор ритуального камня недели"),
    "FUN_1000_333b": ("WeekEnd", "конец недели: доход, содержание, события"),
    "FUN_1000_3956": ("DesertStep", "шаг по пустыне: -29 единиц времени"),
    "FUN_1000_3986": ("AfterLoad", "восстановление после загрузки"),
    "FUN_15ff_0163": ("Victory", "награда за победу"),
    "FUN_15ff_0386": ("Defeat", "штраф за поражение"),
    "FUN_15ff_0562": ("GameOver", "YOULOSE.PIC"),
    "FUN_15ff_05af": ("SpellStopTime", "ОСТАНОВКА ВРЕМЕНИ"),
    "FUN_15ff_063e": ("SpellToCastle", "ПЕРЕХОД К ЗАМКУ"),
    "FUN_15ff_08b1": ("SpellToTown", "ПЕРЕХОД К ГОРОДУ"),
    "FUN_15ff_0ba6": ("SpellGiveArmy", "ДАТЬ АРМИЮ"),
    "FUN_15ff_0e7d": ("SpellGiveMagic", "ДАТЬ ВОЛШЕБСТВО"),
    "FUN_15ff_1325": ("AdventureSpells", "меню заклинаний на карте"),
    "FUN_15ff_265e": ("SiegeCastle", "штурм замка"),
    "FUN_15ff_333b": ("VisitCastle", "замок: хозяин земли / штурм / свой замок"),
    "FUN_1968_0430": ("SpendGold", "списать золото, 1 = не хватает"),
    "FUN_1968_058c": ("BuyUnits", "покупка N единиц: цена N*cost или Random(N*cost) при золоте <= 5000"),
    "FUN_1968_0890": ("ShowArmy", "просмотр армии, присоединение одиночных отрядов"),
    "FUN_1968_0dfa": ("TownWorkers", "наём работников в городе"),
    "FUN_1968_10ff": ("TownBoat", "покупка/отмена корабля"),
    "FUN_1968_1329": ("TownBuySpell", "покупка заклинания"),
    "FUN_1968_1781": ("TownTrade", "торговля 7 товарами"),
    "FUN_1968_1ab0": ("TownContract", "взять контракт на замок"),
    "FUN_1968_1cc6": ("VisitTown", "меню города"),
    "FUN_1968_3541": ("VisitWizard", "Волшебник (код 0Ch)"),
    "FUN_1968_407d": ("ReadScroll", "свиток (код 09h)"),
    "FUN_1968_44ed": ("VisitDwelling", "жилище войск (код 08h)"),
    "FUN_1479_013a": ("BlackSorcerer", "Чёрный колдун (код 1Ch)"),
    "FUN_1479_1602": ("RitualStone", "ритуал создания МУРЛАНТОВ"),
    "FUN_1479_17f9": ("VisitStone", "камень (код 16h)"),
    "FUN_1ece_1eb4": ("ApplyDamage", "вычесть урон из пула HP, вернуть число убитых (-1 = отряд уничтожен)"),
    "FUN_1ece_1fc8": ("CalcDamage", "формула урона и особые свойства войск"),
    "FUN_1ece_24ad": ("Attack", "атака клетка->клетка с обновлением стеков"),
    "FUN_1ece_2a10": ("Shoot", "выстрел"),
    "FUN_1ece_2c14": ("MeleeMove", "ход/атака с ответным ударом"),
    "FUN_1ece_3a0b": ("EnemyTurn", "ход противника (ИИ, заморозка, инфекция)"),
    "FUN_1ece_46a7": ("CastBattleSpell", "боевые заклинания 7..13"),
    "FUN_1ece_4a17": ("BattleSpellMenu", "меню ВОЛШЕБСТВО в бою"),
    "FUN_1ece_5349": ("ControlCheck", "проверка подчинения: count > authority/HP"),
    "FUN_1ece_5433": ("UncontrolledTurn", "ход вышедших из-под контроля"),
    "FUN_1ece_5946": ("Battle", "главный цикл боя"),
    "FUN_25ef_0187": ("InitHero", "стартовые параметры по сложности"),
    "FUN_25ef_216f": ("GenerateWorld", "генерация 5 континентов"),
    "FUN_25ef_2265": ("PlaceHero", "стартовая позиция героя"),
    "FUN_25ef_05a9": ("GenRivers", "реки отрезками Брезенхэма"),
    "FUN_25ef_0ca5": ("AutoTile", "маска соседей и удаление одиночных тайлов"),
    "FUN_25ef_0fa3": ("GenCastles", "5 замков + гарнизоны"),
    "FUN_25ef_1651": ("GenTowns", "5 городов"),
    "FUN_25ef_1b66": ("GenDwellings", "8 жилищ войск"),
    "FUN_25ef_1d83": ("GenArmies", "21 армия на континент"),
    "FUN_1968_5468": ("UnitC_Init", "буферы GetMem, имена спрайтовых PIC, случайные флаги"),
}

FUNC_NAME_RE = re.compile(r"\b((?:thunk_)?FUN_([0-9a-f]{4})_([0-9a-f]{4}))\s*\(")
CALL_RE = re.compile(r"\b(?:thunk_)?FUN_([0-9a-f]{4})_([0-9a-f]{4})\b")
HEX_RE = re.compile(r"\b0x([0-9a-fA-F]+)\b")
DEC_ARG_RE = re.compile(r"[(,]\s*(\d+)\s*(?=[,)])")
STR_LINE_RE = re.compile(r"^0x([0-9A-Fa-f]+) \(len=(\d+)\): ?(.*)$")


def linear(seg, off):
    return (seg - 0x1000) * 16 + off


# ---------------------------------------------------------------------------
def parse_functions(lines):
    """Функция = заголовок (строки после пустой строки) + '{' в 0-й колонке ... '}' в 0-й колонке."""
    funcs = []
    i, n = 0, len(lines)
    while i < n:
        if lines[i].rstrip("\r\n") == "{":
            # заголовок — непустые строки над '{'
            j = i - 1
            while j >= 0 and lines[j].strip() == "":
                j -= 1
            k = j
            while k - 1 >= 0 and lines[k - 1].strip() != "" and not lines[k - 1].startswith("}"):
                k -= 1
            header = " ".join(l.strip() for l in lines[k:j + 1])
            m = FUNC_NAME_RE.search(header)
            # конец функции
            e = i + 1
            while e < n and lines[e].rstrip("\r\n") != "}":
                e += 1
            if m:
                name, seg, off = m.group(1), int(m.group(2), 16), int(m.group(3), 16)
                ret = header[:m.start()].strip()
                params = header[m.end():].rstrip(")").strip()
                funcs.append({
                    "name": name,
                    "seg": seg,
                    "off": off,
                    "linear": linear(seg, off),
                    "start_line": k + 1,
                    "end_line": e + 1,
                    "lines": e - k + 1,
                    "ret": ret,
                    "params": params,
                    "thunk": name.startswith("thunk_"),
                })
            i = e + 1
            continue
        i += 1
    # 'entry' (не декомпилирован Ghidra)
    for idx, l in enumerate(lines):
        if "Unable to decompile 'entry'" in l:
            funcs.append({"name": "entry", "seg": 0x1479, "off": None, "linear": None,
                          "start_line": idx + 1, "end_line": idx + 1, "lines": 1,
                          "ret": "", "params": "", "thunk": False,
                          "note": "точка входа (begin..end главной программы) не декомпилирована Ghidra "
                                  "(перекрытие инструкций у ram:0x147D3 = linear 0x47D3 ≈ 1479:0043, "
                                  "т.е. хвост кода главной программы перед первой функцией 1479:013A)"})
    return funcs


def body_literals(lines, f):
    """Множество числовых литералов в теле функции."""
    text = "".join(lines[f["start_line"] - 1:f["end_line"]])
    lits = {int(h, 16) for h in HEX_RE.findall(text)}
    lits |= {int(d) for d in DEC_ARG_RE.findall(text)}
    return lits, text


def parse_strings(path):
    out = []
    cur = None
    with open(path, encoding="utf-8") as fh:
        for raw in fh:
            raw = raw.rstrip("\n")
            m = STR_LINE_RE.match(raw)
            if m:
                cur = {"file_offset": int(m.group(1), 16), "len": int(m.group(2)),
                       "text": m.group(3), "source": "strings_cp866"}
                out.append(cur)
            elif cur is not None:      # перенос строки внутри текста
                cur["text"] += "\\n" + raw
    return out


def is_text_byte(b):
    return 0x20 <= b <= 0x7E or 0x80 <= b <= 0xAF or 0xE0 <= b <= 0xF1 or 0xB0 <= b <= 0xDF


def scan_exe_strings(exe, funcs_by_seg, seg_bases, lits_cache, known_offsets):
    """Ищет ShortString в области перед каждой функцией, на которые есть литерал-ссылка."""
    found = []
    for seg, flist in funcs_by_seg.items():
        if SEGMENTS.get(seg, ("", "runtime"))[1] == "runtime":
            continue
        prev_end = linear(seg, 0)
        for f in flist:
            if f["linear"] is None:
                continue
            lo, hi = prev_end, f["linear"]
            lits = lits_cache[f["name"]][0]
            p = lo
            while p < hi:
                n = exe[HDR + p]
                if 1 <= n <= 255 and p + 1 + n <= hi:
                    chunk = exe[HDR + p + 1:HDR + p + 1 + n]
                    segoff = p - linear(seg, 0)
                    if all(is_text_byte(b) for b in chunk) and segoff in lits \
                            and (HDR + p) not in known_offsets and n >= 3:
                        found.append({"file_offset": HDR + p, "len": n,
                                      "text": chunk.decode("cp866"), "source": "exe-scan"})
                        p += 1 + n
                        continue
                p += 1
            prev_end = f["linear"]
    return found


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--src", default="KB2.EXE.c")
    ap.add_argument("--strings", default="strings_cp866.txt")
    ap.add_argument("--exe", default="KB2.EXE")
    ap.add_argument("--out", default="docs")
    a = ap.parse_args()

    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    os.chdir(root)
    with open(a.src, encoding="utf-8", errors="replace") as fh:
        lines = fh.readlines()
    exe = open(a.exe, "rb").read()
    cparhdr = struct.unpack_from("<H", exe, 8)[0]
    assert cparhdr * 16 == HDR, f"MZ header size {cparhdr*16:#x} != {HDR:#x}"

    funcs = parse_functions(lines)
    real = [f for f in funcs if f["linear"] is not None]
    real.sort(key=lambda f: (f["linear"], f["thunk"]))
    by_seg = defaultdict(list)
    for f in real:
        by_seg[f["seg"]].append(f)
    seg_bases = sorted(by_seg)

    lits_cache = {f["name"]: body_literals(lines, f) for f in real}

    # ---------------- граф вызовов
    callers = defaultdict(set)
    for f in real:
        text = lits_cache[f["name"]][1]
        callees = set()
        for m in CALL_RE.finditer(text):
            cname = f"FUN_{m.group(1)}_{m.group(2)}"
            if cname != f["name"].replace("thunk_", ""):
                callees.add(cname)
        f["callees"] = sorted(callees)
        for c in callees:
            callers[c].add(f["name"])
    for f in real:
        f["callers"] = sorted(callers.get(f["name"], ()))

    # ---------------- строки
    strings = parse_strings(a.strings)
    known_offsets = {s["file_offset"] for s in strings}
    strings += scan_exe_strings(exe, by_seg, seg_bases, lits_cache, known_offsets)
    ds_lin = linear(DS_SEG, 0)

    unbound = []
    for s in strings:
        lin = s["file_offset"] - HDR
        s["linear"] = lin
        if lin >= ds_lin:
            s["seg"], s["segoff"], s["kind"] = DS_SEG, lin - ds_lin, "data"
            refs = [f["name"] for f in real
                    if s["segoff"] in lits_cache[f["name"]][0]
                    and f"{s['segoff']:#x}," in lits_cache[f["name"]][1].replace(" ", "")]
            s["owner"] = refs[0] if len(refs) == 1 else None
            s["refs"] = refs[:8]
            s["confidence"] = "ref" if refs else "none"
        else:
            seg = max(b for b in seg_bases if linear(b, 0) <= lin)
            s["seg"], s["segoff"], s["kind"] = seg, lin - linear(seg, 0), "code"
            nxt = next((f for f in by_seg[seg] if f["linear"] > lin), None)
            refs = [f["name"] for f in by_seg[seg] if s["segoff"] in lits_cache[f["name"]][0]]
            if nxt and nxt["name"] in refs:
                s["owner"], s["confidence"] = nxt["name"], "ref"
            elif refs:
                s["owner"], s["confidence"] = refs[0], "ref-other"
            elif nxt:
                s["owner"], s["confidence"] = nxt["name"], "adjacent"
            else:
                s["owner"], s["confidence"] = None, "none"
            s["refs"] = refs
        s["addr"] = f"{s['seg']:04X}:{s['segoff']:04X}"
        if s["owner"] is None:
            unbound.append(s)

    # Отбраковка: непривязанная по ссылке строка кода, перекрывающаяся со строкой,
    # на которую есть ссылка, — ложное выравнивание экстрактора (байт перед ShortString
    # случайно совпал с длиной).
    refd = [s for s in strings if s["kind"] == "code" and s["confidence"].startswith("ref")]
    rejected = []
    for s in strings:
        if s["kind"] == "code" and not s["confidence"].startswith("ref"):
            a0, a1 = s["file_offset"], s["file_offset"] + s["len"] + 1
            if any(r is not s and r["file_offset"] < a1 and a0 < r["file_offset"] + r["len"] + 1 for r in refd):
                s["confidence"] = "rejected-overlap"
                rejected.append(s)
    strings = [s for s in strings if s["confidence"] != "rejected-overlap"]

    # Массивы строк в DS: серии с постоянным шагом; ищем в коде индексацию `* step + base`
    ds_strings = sorted((s for s in strings if s["kind"] == "data"), key=lambda s: s["segoff"])
    arrays, run = [], []
    for s in ds_strings:
        if len(run) >= 2 and s["segoff"] - run[-1]["segoff"] != run[-1]["segoff"] - run[-2]["segoff"]:
            arrays.append(run)
            run = [run[-1]] if s["segoff"] - run[-1]["segoff"] <= 0x40 else []
        elif run and s["segoff"] - run[-1]["segoff"] > 0x40:
            arrays.append(run)
            run = []
        run.append(s)
    if run:
        arrays.append(run)
    ds_arrays = []
    for r in arrays:
        if len(r) < 3:
            continue
        step = r[1]["segoff"] - r[0]["segoff"]
        base = r[0]["segoff"]
        pat = re.compile(r"\*\s*(?:0x%x|%d)\s*\+\s*(-?0x[0-9a-f]+|-?\d+)" % (step, step))
        users = []
        for f in real:
            for m in pat.finditer(lits_cache[f["name"]][1]):
                c = int(m.group(1), 0) & 0xFFFF
                if base - 2 * step <= c <= base:
                    users.append(f["name"])
                    break
        for s in r:
            if s["confidence"] == "none":
                s["confidence"] = "array"
                s["refs"] = users[:8]
        ds_arrays.append({"base": base, "step": step, "count": len(r), "users": users,
                          "first": r[0]["text"], "last": r[-1]["text"]})

    fstr = defaultdict(list)
    for s in strings:
        if s["owner"]:
            fstr[s["owner"]].append(s)

    # ---------------- вывод JSON
    os.makedirs(a.out, exist_ok=True)
    js = {
        "header_size": HDR,
        "segments": {f"{k:04X}": {"module": v[0], "class": v[1], "desc": v[2]} for k, v in SEGMENTS.items()},
        "functions": [{
            "name": f["name"], "addr": f"{f['seg']:04X}:{f['off']:04X}", "linear": f["linear"],
            "module": SEGMENTS.get(f["seg"], ("?", "?"))[0],
            "class": SEGMENTS.get(f["seg"], ("?", "?"))[1],
            "lines": [f["start_line"], f["end_line"]],
            "signature": f"{f['ret']} {f['name']}({f['params']})",
            "known": KNOWN.get(f["name"], (None, None))[0],
            "callees": f["callees"], "callers": f["callers"],
            "strings": [s["addr"] for s in fstr[f["name"]]],
        } for f in real],
        "strings": [{k: s[k] for k in ("file_offset", "linear", "addr", "len", "text", "kind",
                                       "owner", "confidence", "refs", "source")} for s in strings],
        "ds_string_arrays": ds_arrays,
        "rejected_strings": [{k: s[k] for k in ("file_offset", "len", "text", "source")} for s in rejected],
    }
    with open(os.path.join(a.out, "function_map.json"), "w", encoding="utf-8") as fh:
        json.dump(js, fh, ensure_ascii=False, indent=1)

    # ---------------- вывод Markdown
    md = []
    w = md.append
    w("# KB2.EXE — реестр функций\n")
    w("> Сгенерировано `scripts/index_kb2.py` из `KB2.EXE.c` и `strings_cp866.txt`. "
      "Не редактировать вручную — правьте таблицы `SEGMENTS`/`KNOWN` в скрипте и перезапускайте.\n")
    w("## Адресация\n")
    w(f"- MZ-заголовок: `{HDR:#x}` байт; `linear = file_offset - 0x1DD0`; `linear = (seg-0x1000)*16 + off`.")
    w(f"- Сегмент данных DS = `{DS_SEG:04X}` (файловое смещение `{HDR + ds_lin:#x}`, инициализированные данные — "
      f"`{len(exe) - HDR - ds_lin:#x}` байт).")
    w("- Строковые литералы Borland лежат **перед** кодом процедуры в её сегменте; "
      "в декомпиляте они видны как аргументы `(смещение, сегмент)` — номер сегмента Ghidra часто подставляет неверно "
      "(«последний вызванный»), но смещение верное.")
    w("- `confidence`: `ref` — литерал смещения найден в теле функции-владельца; `ref-other` — найден в другой функции "
      "сегмента; `adjacent` — только по соседству; `none` — не привязана.\n")

    w("## Модули (сегменты)\n")
    w("| Сегмент | Линейный | Модуль | Класс | Функций | Строк кода C | Строк-литералов | Назначение |")
    w("|---|---|---|---|---:|---:|---:|---|")
    tot = defaultdict(int)
    for seg in seg_bases:
        fl = by_seg[seg]
        mod, cls, desc = SEGMENTS.get(seg, ("?", "?", ""))
        nlines = sum(f["lines"] for f in fl)
        nstr = sum(len(fstr[f["name"]]) for f in fl)
        tot[cls + "_f"] += len(fl)
        tot[cls + "_l"] += nlines
        w(f"| `{seg:04X}` | `{linear(seg, 0):05X}` | {mod} | {cls} | {len(fl)} | {nlines} | {nstr} | {desc} |")
    w(f"| `{DS_SEG:04X}` | `{ds_lin:05X}` | DS (данные) | data | – | – | "
      f"{sum(1 for s in strings if s['kind'] == 'data')} | Типизированные константы, переменные |")
    w("")
    w(f"Итого: игровая логика — **{tot['game_f']}** функций / {tot['game_l']} строк C; "
      f"рантайм Borland — **{tot['runtime_f']}** функций / {tot['runtime_l']} строк C; "
      f"строк: {len(strings)} (из них найдено сканером EXE: "
      f"{sum(1 for s in strings if s['source'] == 'exe-scan')}).\n")
    for f in funcs:
        if f["name"] == "entry":
            w(f"> **entry** (строка {f['start_line']} в KB2.EXE.c): {f['note']}. "
              "Нужна ручная дизассемблировка в Ghidra (главный цикл игры).\n")
    w("> Массивы строк в DS выделены эвристически (постоянный шаг между ShortString) — границы соседних "
      "массивов могут сдвигаться на 1 элемент.\n")

    for cls_title, cls in (("Игровая логика", "game"), ("Рантайм Borland Pascal", "runtime")):
        w(f"## {cls_title}\n")
        for seg in seg_bases:
            if SEGMENTS.get(seg, ("", "?"))[1] != cls:
                continue
            mod = SEGMENTS[seg][0]
            w(f"### `{seg:04X}` — {mod}\n")
            w("| Адрес | Функция | Строки C | Имя/роль | Выз.→ | ←Выз. | Сигнатура |")
            w("|---|---|---|---|---:|---:|---|")
            for f in by_seg[seg]:
                kn = KNOWN.get(f["name"])
                role = f"**{kn[0]}** — {kn[1]}" if kn else ""
                sig = f"`{f['ret']} ({f['params']})`".replace("|", "\\|")
                w(f"| `{f['seg']:04X}:{f['off']:04X}` | {f['name']} | {f['start_line']}–{f['end_line']} | "
                  f"{role} | {len(f['callees'])} | {len(f['callers'])} | {sig} |")
                for s in fstr[f["name"]]:
                    t = s["text"].replace("|", "\\|")
                    t = t if len(t) <= 70 else t[:67] + "..."
                    flag = "" if s["confidence"] == "ref" else f" _{s['confidence']}_"
                    src = " ⟨exe-scan⟩" if s["source"] == "exe-scan" else ""
                    w(f"|  | ↳ `{s['addr']}` |  | «{t}»{flag}{src} |  |  |  |")
            w("")

    w("## Массивы строк в DS (string[N], индексируются `i*step + base`)\n")
    w("| DS:base | Шаг | Кол-во | Первый … последний | Используется в |")
    w("|---|---:|---:|---|---|")
    for ar in ds_arrays:
        w(f"| `{ar['base']:04X}` | {ar['step']:#x} | {ar['count']} | «{ar['first'][:24]}» … «{ar['last'][:24]}» | "
          f"{', '.join(sorted(set(ar['users']))[:6]) or '—'} |")
    w("")
    w("## Строки сегмента данных (DS)\n")
    w("| Файл. смещение | DS:off | Текст | Ссылки |")
    w("|---|---|---|---|")
    for s in strings:
        if s["kind"] == "data":
            t = s["text"].replace("|", "\\|")
            t = t if len(t) <= 60 else t[:57] + "..."
            w(f"| `{s['file_offset']:#07x}` | `{s['segoff']:04X}` | «{t}» | {', '.join(s['refs'][:4]) or '—'} |")
    w("")
    if [s for s in unbound if s["kind"] == "code"]:
        w("## Непривязанные строки кода\n")
        for s in unbound:
            if s["kind"] == "code":
                w(f"- `{s['addr']}` «{s['text'][:60]}»")
        w("")
    with open(os.path.join(a.out, "function_map.md"), "w", encoding="utf-8") as fh:
        fh.write("\n".join(md))

    # краткая статистика в консоль
    conf = defaultdict(int)
    for s in strings:
        conf[s["confidence"]] += 1
    print(f"functions: {len(real)} (+entry), strings: {len(strings)} conf={dict(conf)}")
    for seg in seg_bases:
        print(f"  {seg:04X} {SEGMENTS.get(seg, ('?',))[0]:24s} {len(by_seg[seg]):3d} funcs, "
              f"{sum(len(fstr[f['name']]) for f in by_seg[seg]):3d} strings")


if __name__ == "__main__":
    sys.exit(main())
