#!/usr/bin/env python3
"""
unpack_assets.py — проверочный распаковщик ресурсов King's Bounty 2 (1993).

Экспорт (по умолчанию в ./export):
  png/screens/<NAME>.png         полноэкранные PIC (640x350, RLE по 4 плоскостям EGA)
  png/sprites/<NAME>_sheet.png   спрайтовые банки (тайлы 96x60), лист 4xN с подписями-рамками
  png/sprites/<NAME>/NN.png      отдельные спрайты (цвет 10 = прозрачный, через tRNS)
  png/font/KB2_FNT.png           шрифт 8x8, сетка 16x15 символов
  png/maps/<SAVE>_cN.png         рендер карт континентов из KB2.DAT/*.KB2 (масштаб 1/4)
  json/KB2_FNT.json              глифы шрифта
  json/<SAVE>.json               разобранный KB2.DAT / *.KB2
  json/MAPS_TXT.json             MAPS.TXT (бланк карт + таблицы замков/городов)
  json/troops.json               таблица войск из KB2.EXE (DS:0126, 30 x 18 байт)

Только стандартная библиотека Python (PNG пишется вручную через zlib).
Запуск:  python scripts/unpack_assets.py [--src .] [--out export] [--map-scale 4]
Описание форматов: docs/assets_format.md
"""
import argparse
import json
import os
import re
import struct
import sys
import zlib

# ---------------------------------------------------------------- константы
SCREEN_W, SCREEN_H = 640, 350          # EGA mode 10h
PLANE_BYTES = SCREEN_W // 8 * SCREEN_H  # 28000
TILE_W, TILE_H = 96, 60                # спрайт/тайл карты
TILE_ROW = TILE_W // 8                 # 12 байт на строку плоскости
TILE_PLANE = TILE_ROW * TILE_H         # 720
TILE_BYTES = TILE_PLANE * 4            # 2880 = 0xB40
TRANSPARENT = 10                       # светло-зелёный — ключ прозрачности (FUN_2549_0209)
PLANE_ORDER = (3, 2, 1, 0)             # порядок плоскостей в файлах: Map Mask 8,4,2,1

EGA_PALETTE = [
    (0x00, 0x00, 0x00), (0x00, 0x00, 0xAA), (0x00, 0xAA, 0x00), (0x00, 0xAA, 0xAA),
    (0xAA, 0x00, 0x00), (0xAA, 0x00, 0xAA), (0xAA, 0x55, 0x00), (0xAA, 0xAA, 0xAA),
    (0x55, 0x55, 0x55), (0x55, 0x55, 0xFF), (0x55, 0xFF, 0x55), (0x55, 0xFF, 0xFF),
    (0xFF, 0x55, 0x55), (0xFF, 0x55, 0xFF), (0xFF, 0xFF, 0x55), (0xFF, 0xFF, 0xFF),
]

SCREEN_PICS = ["TITL", "TOWN", "STATUS", "CHARM", "YOULOSE"]
# банк спрайтов = старший полубайт кода тайла (DS:1768 + bank*4 -> far ptr)
SPRITE_BANKS = {
    0: "SUBJECT1", 1: "SUBJECT2", 2: "DESERT", 3: "WATER", 4: "WOOD", 5: "MOUNTAIN",
    # 6: DS:1794 — рабочий буфер на 3 спрайта (заполняется во время игры)
    # 7: DS:1790 — буфер 15 спрайтов войск, подгружается из ARMYn.PIC (FUN_2549_0911)
    8: "MONEY",
}
EXTRA_SPRITE_FILES = ["ENEMY", "ARMY0", "ARMY1", "ARMY2", "ARMY3", "ARMY4", "ARMY5"]

# сейв / KB2.DAT
SAVE_SIZE = 27729
FLAGS_COUNT = 0x5536          # 21814 булевых байт DS:1AAC..6FE1
FLAGS_PACKED = (FLAGS_COUNT + 7) // 8   # 2727
DATA_DS = 0x6FE2              # начало блока данных в DS
DATA_WORDS = 0x30D5           # 12501 слов = 25002 байта  -> DS:6FE2..D18B
MAP_DS = 0x70EE               # карта континента 1 (DS:5FEA + cont*0x1104, cont = 1..5)
MAP_DIM = 66                  # 0x42
MAP_STRIDE = 0x1104           # 66*66
CONTINENTS = 5
CONTINENT_NAMES = ["РАВНОЛЕСЬЕ", "ЗАБОЛОТИЯ", "ТАЙГАНИЯ", "АЛЬПИЯ", "САХАРИЯ"]  # порядок по MAPS.TXT


# ---------------------------------------------------------------- PNG
def write_png(path, width, height, rows, palette=EGA_PALETTE, transparent=None):
    """rows: список bytes/bytearray длиной width, значения — индексы палитры."""
    os.makedirs(os.path.dirname(path), exist_ok=True)

    def chunk(tag, data):
        return struct.pack(">I", len(data)) + tag + data + struct.pack(">I", zlib.crc32(tag + data) & 0xFFFFFFFF)

    raw = b"".join(b"\x00" + bytes(r) for r in rows)
    png = b"\x89PNG\r\n\x1a\n"
    png += chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 3, 0, 0, 0))
    png += chunk(b"PLTE", b"".join(bytes(c) for c in palette))
    if transparent is not None:
        trns = bytearray([255] * len(palette))
        trns[transparent] = 0
        png += chunk(b"tRNS", bytes(trns))
    png += chunk(b"IDAT", zlib.compress(raw, 9))
    png += chunk(b"IEND", b"")
    with open(path, "wb") as fh:
        fh.write(png)


def planes_to_pixels(planes, width, height):
    """planes: dict plane_index -> bytes (width/8*height). Возвращает список строк индексов 0..15."""
    bpr = width // 8
    rows = []
    for y in range(height):
        row = bytearray(width)
        for p, data in planes.items():
            bit = 1 << p
            base = y * bpr
            for xb in range(bpr):
                b = data[base + xb]
                if b:
                    x0 = xb * 8
                    for k in range(8):
                        if b & (0x80 >> k):
                            row[x0 + k] |= bit
        rows.append(row)
    return rows


# ---------------------------------------------------------------- полноэкранные PIC
def rle_decode_plane(data):
    """RLE FUN_2549_0024: байт 00h/FFh + word count -> повтор; иначе литерал."""
    out = bytearray()
    i, n = 0, len(data)
    while i < n:
        b = data[i]
        if b in (0x00, 0xFF):
            cnt = struct.unpack_from("<H", data, i + 1)[0]
            out += bytes([b]) * cnt
            i += 3
        else:
            out.append(b)
            i += 1
    return bytes(out)


def decode_screen_pic(blob):
    planes, pos, info = {}, 0, []
    for p in PLANE_ORDER:
        size = struct.unpack_from("<H", blob, pos)[0]
        pos += 2
        chunk = blob[pos:pos + size]
        pos += size
        if size >= PLANE_BYTES:      # несжатая плоскость (ветка `uVar11 >= 28000`)
            plane = chunk[:PLANE_BYTES]
            mode = "raw"
        else:
            plane = rle_decode_plane(chunk)
            mode = "rle"
        if len(plane) != PLANE_BYTES:
            raise ValueError(f"plane {p}: decoded {len(plane)} != {PLANE_BYTES}")
        planes[p] = plane
        info.append({"plane": p, "stored": size, "mode": mode})
    if pos != len(blob):
        raise ValueError(f"trailing bytes: {len(blob) - pos}")
    return planes_to_pixels(planes, SCREEN_W, SCREEN_H), info


# ---------------------------------------------------------------- спрайты
def decode_sprite(blob, index):
    base = index * TILE_BYTES
    planes = {p: blob[base + k * TILE_PLANE: base + (k + 1) * TILE_PLANE] for k, p in enumerate(PLANE_ORDER)}
    return planes_to_pixels(planes, TILE_W, TILE_H)


def sprite_sheet(sprites, cols=4, gap=2, bg=8):
    n = len(sprites)
    rows_n = (n + cols - 1) // cols
    W = cols * (TILE_W + gap) + gap
    H = rows_n * (TILE_H + gap) + gap
    canvas = [bytearray([bg]) * W for _ in range(H)]
    for i, spr in enumerate(sprites):
        ox = gap + (i % cols) * (TILE_W + gap)
        oy = gap + (i // cols) * (TILE_H + gap)
        for y, r in enumerate(spr):
            canvas[oy + y][ox:ox + TILE_W] = r
    return W, H, canvas


# ---------------------------------------------------------------- шрифт
def export_font(blob, out):
    n = len(blob) // 8
    glyphs = [blob[i * 8:(i + 1) * 8] for i in range(n)]
    cols, scale = 16, 2
    rows_n = (n + cols - 1) // cols
    cell = 8 * scale + 2
    W, H = cols * cell, rows_n * cell
    canvas = [bytearray([1]) * W for _ in range(H)]
    for c, g in enumerate(glyphs):
        ox, oy = (c % cols) * cell + 1, (c // cols) * cell + 1
        for y in range(8):
            for x in range(8):
                v = 15 if g[y] & (0x80 >> x) else 0
                for sy in range(scale):
                    for sx in range(scale):
                        canvas[oy + y * scale + sy][ox + x * scale + sx] = v
    write_png(os.path.join(out, "png", "font", "KB2_FNT.png"), W, H, canvas)
    js = {"format": "8x8 1bpp, MSB = левый пиксель, 8 байт/символ, коды 0..%d (CP866)" % (n - 1),
          "count": n,
          "glyphs": {f"{c:02X}": {"char": bytes([c]).decode("cp866", "replace") if c >= 0x20 else None,
                                  "rows": [f"{b:08b}".replace("0", ".").replace("1", "#") for b in g]}
                     for c, g in enumerate(glyphs)}}
    dump_json(os.path.join(out, "json", "KB2_FNT.json"), js)
    return n


# ---------------------------------------------------------------- сейв / KB2.DAT
def unpack_flags(packed):
    """Обратное к FUN_1000_0229: LSB-first, 8 флагов в байте."""
    flags = bytearray(FLAGS_COUNT)
    for i in range(FLAGS_COUNT):
        flags[i] = (packed[i >> 3] >> (i & 7)) & 1
    return flags


class SaveData:
    def __init__(self, blob):
        if len(blob) != SAVE_SIZE:
            raise ValueError(f"size {len(blob)} != {SAVE_SIZE}")
        self.flags = unpack_flags(blob[:FLAGS_PACKED])
        self.data = blob[FLAGS_PACKED:]
        assert len(self.data) == DATA_WORDS * 2

    # доступ по DS-адресу
    def b(self, ds):
        return self.data[ds - DATA_DS]

    def w(self, ds):
        return struct.unpack_from("<H", self.data, ds - DATA_DS)[0]

    def l(self, ds):
        return struct.unpack_from("<i", self.data, ds - DATA_DS)[0]

    def map(self, cont):  # cont = 1..5
        o = MAP_DS - DATA_DS + (cont - 1) * MAP_STRIDE
        m = self.data[o:o + MAP_STRIDE]
        # хранение по столбцам: байт [x*66 + y]; возвращаем строки экрана grid[y][x]
        return [[m[x * MAP_DIM + y] for x in range(MAP_DIM)] for y in range(MAP_DIM)]

    def explored(self, cont):
        o = (cont - 1) * MAP_STRIDE
        m = self.flags[o:o + MAP_STRIDE]
        return [[m[x * MAP_DIM + y] for x in range(MAP_DIM)] for y in range(MAP_DIM)]


def parse_save(blob, troops):
    s = SaveData(blob)
    army = []
    for i in range(10):                         # DS:D0E0, 10 слотов по 3 байта (FUN_1000_20f7)
        t, cnt = s.b(0xD0E0 + i * 3), s.w(0xD0E1 + i * 3)
        if t < 100:
            army.append({"slot": i, "type": t,
                         "name": troops[t]["name"] if t < len(troops) else None, "count": cnt})
    enemies = []
    for c in range(CONTINENTS):                 # DS:C9D2 + (c)*0x165, 21 запись x 17 байт (FUN_2549_0698)
        for k in range(21):
            o = 0xC9D2 + c * 0x165 + k * 0x11
            rec = bytes(s.data[o - DATA_DS:o - DATA_DS + 0x11])
            enemies.append({"continent": c + 1, "index": k, "x": rec[0], "y": rec[1], "raw": rec.hex()})
    known = {
        "continent (DS:D188)": s.b(0xD188),
        "hero_x (DS:70A4)": s.b(0x70A4),
        "hero_y (DS:70A5)": s.b(0x70A5),
        "gold (DS:70DA, longint)": s.l(0x70DA),
        "authority_base (DS:D166, longint)": s.l(0xD166),
        "authority_bonus (DS:D16A, longint)": s.l(0xD16A),
        "weekly_income (DS:D17E, longint)": s.l(0xD17E),
        "magic_power (DS:D170)": s.b(0xD170),
        "max_spells (DS:70E8)": s.b(0x70E8),
        "tornado_count (DS:D18A)": s.b(0xD18A),
        "map_pieces (DS:D184)": s.b(0xD184),
    }
    extra_flags = list(s.flags[CONTINENTS * MAP_STRIDE:])   # DS:6FC0..6FE1 (34 шт.)
    js = {
        "size": len(blob),
        "layout": {"flags_packed_bytes": FLAGS_PACKED, "flags_count": FLAGS_COUNT,
                   "data_bytes": DATA_WORDS * 2, "data_ds_origin": f"{DATA_DS:04X}"},
        "known_fields": known,
        "army": army,
        "extra_flags_DS6FC0": extra_flags,
        "continents": [{"index": c, "name": CONTINENT_NAMES[c - 1],
                        "tiles_hex_rows_y": [" ".join(f"{v:02x}" for v in row) for row in s.map(c)],
                        "explored_rows_y": ["".join("#" if v else "." for v in row) for row in s.explored(c)]}
                       for c in range(1, CONTINENTS + 1)],
        "enemies": enemies,
    }
    return s, js


def render_map(save, cont, banks, scale, path):
    """Рендер континента: каждый код тайла = (bank<<4)|index (FUN_2549_01a3)."""
    tw, th = TILE_W // scale, TILE_H // scale
    cache = {}
    missing = 9   # «нет спрайта» — магента (13)

    def tile(code):
        if code not in cache:
            bank, idx = code >> 4, code & 15
            blob = banks.get(bank)
            if blob is not None and (idx + 1) * TILE_BYTES <= len(blob):
                full = decode_sprite(blob, idx)
                cache[code] = [bytes(full[y * scale][x * scale] for x in range(tw)) for y in range(th)]
            else:
                cache[code] = [bytes([13]) * tw for _ in range(th)]
        return cache[code]

    m = save.map(cont)
    rows = []
    for r in range(MAP_DIM):
        tiles = [tile(code) for code in m[r]]
        for y in range(th):
            rows.append(b"".join(t[y] for t in tiles))
    hx, hy = save.b(0x70A4), save.b(0x70A5)
    if save.b(0xD188) == cont and hx < MAP_DIM and hy < MAP_DIM:  # рамка вокруг героя
        y0, x0 = hy * th, hx * tw
        rows = [bytearray(r) for r in rows]
        for x in range(x0, x0 + tw):
            rows[y0][x] = rows[y0 + th - 1][x] = 12
        for y in range(y0, y0 + th):
            rows[y][x0] = rows[y][x0 + tw - 1] = 12
    write_png(path, MAP_DIM * tw, MAP_DIM * th, rows)
    return len(cache), missing


# ---------------------------------------------------------------- войска из EXE
def read_troops(exe_path):
    exe = open(exe_path, "rb").read()
    hdr = struct.unpack_from("<H", exe, 8)[0] * 16
    ds_file = hdr + (0x298D - 0x1000) * 16
    troops = []
    for t in range(30):
        r = exe[ds_file + 0x126 + t * 0x12: ds_file + 0x126 + (t + 1) * 0x12]
        n = r[0]
        cost, moves, flags, w4, w6 = struct.unpack_from("<HBBHH", r, 10)
        troops.append({"id": t, "name": r[1:1 + n].decode("cp866"), "cost": cost, "moves": moves,
                       "flags_hex": f"{flags:02X}",
                       # гипотезы (сверить в Фазе 2 с экраном CHARM/наймом):
                       "flies?": bool(flags & 0x80),            # bit7
                       "retaliations?": (flags >> 5) & 3,       # bits 5-6
                       "shots?": flags & 0x1F,                  # bits 0-4
                       "word_a": w4, "word_b": w6,
                       "sprite": {"file": f"ARMY{t // 5}.PIC", "frames": [(t % 5) * 3 + k for k in range(3)]},
                       "raw": r[10:].hex()})
    return troops


# ---------------------------------------------------------------- MAPS.TXT
def parse_maps_txt(path):
    text = open(path, "rb").read().decode("cp866")
    lines = text.splitlines()
    castles, towns = [], []
    row_re = re.compile(r"(\d+)\s+(\S+)\s+(\S+)\s*$")
    for ln in lines:
        m = row_re.search(ln)
        if m and int(m.group(1)) == len(castles) + 1:
            castles.append(m.group(2))
            towns.append(m.group(3))
    names = []
    for ln in lines:
        if "═" not in ln and "║" not in ln:
            names += [t for t in ln.split() if t.isupper() and t.isalpha() and len(t) > 4]
    frame_w = lines[1].index("╗") - lines[1].index("╔") - 1 if "╔" in lines[1] else None
    frame_h = next((i for i, l in enumerate(lines[2:], 2) if "╚" in l), 0) - 2
    return {"description": "Текстовый бланк для ручной зарисовки карт (печатается игроком; EXE его не читает)",
            "encoding": "cp866", "line_count": len(lines),
            "continents_in_file_order": names[:5], "frame_inner_size": [frame_w, frame_h],
            "castles": castles, "towns": towns, "text": lines}


def dump_json(path, obj):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="utf-8") as fh:
        json.dump(obj, fh, ensure_ascii=False, indent=1)


# ---------------------------------------------------------------- main
def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--src", default=None, help="папка с ресурсами (по умолчанию корень проекта)")
    ap.add_argument("--out", default=None, help="папка экспорта (по умолчанию <src>/export)")
    ap.add_argument("--map-scale", type=int, default=4, help="делитель размера тайла для рендера карт (1..12)")
    a = ap.parse_args()
    src = a.src or os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    out = a.out or os.path.join(src, "export")
    P = lambda n: os.path.join(src, n)
    report = {}

    # 1. полноэкранные
    for name in SCREEN_PICS:
        blob = open(P(name + ".PIC"), "rb").read()
        rows, info = decode_screen_pic(blob)
        write_png(os.path.join(out, "png", "screens", name + ".png"), SCREEN_W, SCREEN_H, rows)
        report[name + ".PIC"] = {"type": "screen", "planes": info}
        print(f"[screen] {name}.PIC  {len(blob)} B -> 640x350  " +
              ", ".join(f"p{i['plane']}:{i['mode']}{i['stored']}" for i in info))

    # 2. спрайтовые банки
    banks = {}
    for bank, name in list(SPRITE_BANKS.items()) + [(None, n) for n in EXTRA_SPRITE_FILES]:
        blob = open(P(name + ".PIC"), "rb").read()
        if len(blob) % TILE_BYTES:
            raise ValueError(f"{name}.PIC: {len(blob)} not multiple of {TILE_BYTES}")
        if bank is not None:
            banks[bank] = blob
        n = len(blob) // TILE_BYTES
        sprites = [decode_sprite(blob, i) for i in range(n)]
        W, H, sheet = sprite_sheet(sprites)
        write_png(os.path.join(out, "png", "sprites", f"{name}_sheet.png"), W, H, sheet)
        for i, spr in enumerate(sprites):
            write_png(os.path.join(out, "png", "sprites", name, f"{i:02d}.png"), TILE_W, TILE_H, spr,
                      transparent=TRANSPARENT)
        report[name + ".PIC"] = {"type": "sprites", "count": n, "bank": bank}
        print(f"[sprite] {name}.PIC  {len(blob)} B -> {n} x 96x60" + (f"  (bank {bank})" if bank is not None else ""))

    # 3. шрифт
    n = export_font(open(P("KB2.FNT"), "rb").read(), out)
    report["KB2.FNT"] = {"type": "font", "glyphs": n}
    print(f"[font]   KB2.FNT  -> {n} glyphs 8x8")

    # 4. войска (нужны для подписей армии в сейвах)
    troops = read_troops(P("KB2.EXE"))
    dump_json(os.path.join(out, "json", "troops.json"), troops)
    print(f"[exe]    troops table -> {len(troops)} records")

    # 5. KB2.DAT и сейвы
    saves = ["KB2.DAT"] + sorted(f for f in os.listdir(src) if f.upper().endswith(".KB2"))
    for fn in saves:
        blob = open(P(fn), "rb").read()
        save, js = parse_save(blob, troops)
        base = fn.replace(".", "_")
        dump_json(os.path.join(out, "json", base + ".json"), js)
        used = set()
        for c in range(1, CONTINENTS + 1):
            for row in save.map(c):
                used.update(row)
            render_map(save, c, banks, max(1, min(12, a.map_scale)),
                       os.path.join(out, "png", "maps", f"{base}_c{c}.png"))
        unknown = sorted(c for c in used if c >> 4 not in banks or (c & 15) * TILE_BYTES >= len(banks[c >> 4]))
        k = js["known_fields"]
        print(f"[save]   {fn}: cont={k['continent (DS:D188)']} hero=({k['hero_x (DS:70A4)']},"
              f"{k['hero_y (DS:70A5)']}) gold={k['gold (DS:70DA, longint)']} army={len(js['army'])} "
              f"tile codes={len(used)} unknown={['%02x' % c for c in unknown]}")
        report[fn] = {"type": "save", "tile_codes": sorted(used), "unknown_codes": unknown}

    # 6. MAPS.TXT
    mt = parse_maps_txt(P("MAPS.TXT"))
    dump_json(os.path.join(out, "json", "MAPS_TXT.json"), mt)
    print(f"[text]   MAPS.TXT -> {len(mt['castles'])} castles, {len(mt['towns'])} towns, "
          f"continents={mt['continents_in_file_order']}")

    dump_json(os.path.join(out, "json", "_report.json"), report)
    print(f"done -> {out}")


if __name__ == "__main__":
    sys.exit(main())
