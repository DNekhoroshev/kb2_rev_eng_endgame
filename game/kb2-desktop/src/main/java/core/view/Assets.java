package core.view;

import core.legacy.FontDecoder;
import core.legacy.LegacyResources;
import core.legacy.PicDecoder;

import javax.imageio.ImageIO;
import java.awt.image.BufferedImage;
import java.io.IOException;
import java.io.InputStream;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

/** Загрузка оригинальных ресурсов KB2 из classpath и внешних PNG новых спрайтов Мальгримии. */
public final class Assets {
    public record Sprite(byte[] indexed, int[] rgb, int width, int height) {
        static Sprite indexed(byte[] pixels) {
            return new Sprite(pixels, null, PicDecoder.TILE_WIDTH, PicDecoder.TILE_HEIGHT);
        }

        static Sprite rgb(int[] pixels, int w, int h) {
            return new Sprite(null, pixels, w, h);
        }
    }

    private static final Map<Integer, String> BANK_FILES = Map.of(
            0, "SUBJECT1.PIC", 1, "SUBJECT2.PIC", 2, "DESERT.PIC", 3, "WATER.PIC",
            4, "WOOD.PIC", 5, "MOUNTAIN.PIC", 8, "MONEY.PIC");

    private static final Map<Integer, String> PNG_ALIASES = Map.of(
            30, "naids", 31, "tritons", 32, "moroki", 33, "krakeny", 40, "undin");

    private final Path externalRoot;
    private final FontDecoder font;
    private final Map<String, byte[]> screens = new HashMap<>();
    private final Map<Integer, List<byte[]>> banks = new HashMap<>();
    private final Map<Integer, List<byte[]>> armyBanks = new HashMap<>();
    private final Map<Integer, Sprite> troopSprites = new HashMap<>();
    private final Map<Integer, Sprite> specialTiles = new HashMap<>();

    public Assets() {
        this(null);
    }

    /** externalRoot — необязательная папка с внешними PNG (assets/malgrimia). */
    public Assets(Path externalRoot) {
        this.externalRoot = externalRoot;
        try {
            this.font = new FontDecoder(LegacyResources.bytes("KB2.FNT"));
        } catch (IOException e) {
            throw new IllegalStateException("Не удалось загрузить встроенный KB2.FNT", e);
        }
    }

    public FontDecoder font() {
        return font;
    }

    /** Полноэкранная картинка TITL, TOWN, STATUS, CHARM, YOULOSE (или null, если файла нет). */
    public byte[] screen(String name) {
        if (screens.containsKey(name)) {
            return screens.get(name);
        }
        byte[] result = null;
        byte[] raw = LegacyResources.bytesOrNull(name + ".PIC");
        if (raw != null) {
            try {
                result = PicDecoder.screen(raw);
            } catch (RuntimeException e) {
                result = null;
            }
        }
        screens.put(name, result);
        return result;
    }

    private List<byte[]> bank(int bank) {
        if (banks.containsKey(bank)) {
            return banks.get(bank);
        }
        List<byte[]> list = new ArrayList<>();
        String name = BANK_FILES.get(bank);
        byte[] raw = name == null ? null : LegacyResources.bytesOrNull(name);
        if (raw != null) {
            try {
                list = PicDecoder.sprites(raw);
            } catch (RuntimeException e) {
                list = new ArrayList<>();
            }
        }
        banks.put(bank, list);
        return list;
    }

    private List<byte[]> armyBank(int n) {
        if (armyBanks.containsKey(n)) {
            return armyBanks.get(n);
        }
        List<byte[]> list = new ArrayList<>();
        byte[] raw = LegacyResources.bytesOrNull("ARMY" + n + ".PIC");
        if (raw != null) {
            try {
                list = PicDecoder.sprites(raw);
            } catch (RuntimeException e) {
                list = new ArrayList<>();
            }
        }
        armyBanks.put(n, list);
        return list;
    }

    /** Спрайт тайла карты по коду (bank<<4)|index, включая особые тайлы Мальгримии. */
    public Sprite tileSprite(int code) {
        if (code == 0x90 || code == 0x91 || code == 0x93) {
            return specialTiles.computeIfAbsent(code, this::makeSpecialTile);
        }
        int bank = code >> 4;
        int index = code & 0x0F;
        List<byte[]> list = bank(bank);
        if (index >= 0 && index < list.size()) {
            return Sprite.indexed(list.get(index));
        }
        return null;
    }

    private Sprite makeSpecialTile(int code) {
        if (code == 0x90) {
            byte[] src = findSprite(5, 15);
            if (src == null) {
                src = findSprite(5, 0);
            }
            return src == null ? null : Sprite.indexed(recolor(src, map(
                    0, 0, 1, 0, 2, 0, 3, 8, 4, 8, 5, 8, 6, 8, 7, 8, 8, 0, 9, 8, 10, 8, 11, 7, 12, 8, 13, 8, 14, 8, 15, 7)));
        }
        if (code == 0x91) {
            byte[] src = findSprite(0, 4);
            if (src == null) {
                src = findSprite(0, 2);
            }
            return src == null ? null : Sprite.indexed(recolor(src, map(
                    0, 0, 1, 1, 2, 0, 3, 1, 4, 5, 5, 5, 6, 1, 7, 8, 8, 0, 9, 1, 10, 10, 11, 9, 12, 5, 13, 13, 14, 1, 15, 7)));
        }
        byte[] src = findSprite(3, 15);
        if (src == null) {
            return null;
        }
        return Sprite.indexed(recolor(src, map(
                0, 0, 1, 0, 2, 0, 3, 1, 4, 0, 5, 1, 6, 0, 7, 1, 8, 0, 9, 1, 10, 1, 11, 9, 12, 5, 13, 5, 14, 3, 15, 3)));
    }

    private byte[] findSprite(int bank, int index) {
        List<byte[]> list = bank(bank);
        return index >= 0 && index < list.size() ? list.get(index) : null;
    }

    /** Спрайт отряда: оригинальный кадр ARMYn.PIC, PNG из assets/malgrimia или перекрашенный аналог. */
    public Sprite troopSprite(int troopId) {
        if (troopId < 30) {
            List<byte[]> list = armyBank(troopId / 5);
            int idx = (troopId % 5) * 3;
            return idx < list.size() ? Sprite.indexed(list.get(idx)) : null;
        }
        if (troopSprites.containsKey(troopId)) {
            return troopSprites.get(troopId);
        }
        Sprite external = loadExternal(troopId);
        if (external != null) {
            troopSprites.put(troopId, external);
            return external;
        }
        Sprite fallback = fallbackTroop(troopId);
        troopSprites.put(troopId, fallback);
        return fallback;
    }

    private Sprite loadExternal(int troopId) {
        List<Path> dirs = new ArrayList<>();
        if (externalRoot != null) {
            dirs.add(externalRoot.resolve("assets/malgrimia"));
        }
        dirs.add(Path.of("assets/malgrimia").toAbsolutePath());
        dirs.add(Path.of("game/assets/malgrimia").toAbsolutePath());
        List<String> names = new ArrayList<>();
        names.add("troop" + troopId + ".png");
        names.add("troop_" + troopId + ".png");
        names.add(troopId + ".png");
        String alias = PNG_ALIASES.get(troopId);
        if (alias != null) {
            names.add(alias + ".png");
        }
        if (troopId == 30) {
            names.add("nayady.png");
        }
        for (Path dir : dirs) {
            for (String name : names) {
                Path file = dir.resolve(name);
                if (Files.isRegularFile(file)) {
                    Sprite s = readPng(file);
                    if (s != null) {
                        return s;
                    }
                }
            }
        }
        for (String name : names) {
            try (InputStream in = Assets.class.getResourceAsStream("/assets/malgrimia/" + name)) {
                if (in != null) {
                    Sprite s = readPng(in);
                    if (s != null) {
                        return s;
                    }
                }
            } catch (IOException ignored) {
                // попробуем следующее имя
            }
        }
        return null;
    }

    private static Sprite readPng(Path file) {
        try {
            return readPng(ImageIO.read(file.toFile()));
        } catch (IOException e) {
            return null;
        }
    }

    private static Sprite readPng(InputStream in) {
        try {
            return readPng(ImageIO.read(in));
        } catch (IOException e) {
            return null;
        }
    }

    private static Sprite readPng(BufferedImage img) {
        if (img == null) {
            return null;
        }
        int w = PicDecoder.TILE_WIDTH;
        int h = PicDecoder.TILE_HEIGHT;
        int[] pixels = new int[w * h];
        int sw = img.getWidth();
        int sh = img.getHeight();
        for (int y = 0; y < h; y++) {
            int sy = y * sh / h;
            for (int x = 0; x < w; x++) {
                int sx = x * sw / w;
                pixels[y * w + x] = img.getRGB(sx, sy);
            }
        }
        return Sprite.rgb(pixels, w, h);
    }

    private Sprite fallbackTroop(int troopId) {
        int base;
        int[] palette;
        switch (troopId) {
            case 30 -> {
                base = 5;
                palette = map(0, 0, 1, 9, 2, 11, 3, 11, 4, 3, 5, 13, 6, 3, 7, 15, 8, 7, 9, 9, 10, 10, 11, 11, 12, 11, 13, 15, 14, 11, 15, 15);
            }
            case 31 -> {
                base = 9;
                palette = map(0, 0, 1, 1, 2, 3, 3, 11, 4, 1, 5, 3, 6, 1, 7, 11, 8, 1, 9, 9, 10, 10, 11, 11, 12, 3, 13, 11, 14, 11, 15, 11);
            }
            case 32 -> {
                base = 17;
                palette = map(0, 0, 1, 1, 2, 1, 3, 9, 4, 5, 5, 5, 6, 5, 7, 8, 8, 5, 9, 9, 10, 10, 11, 13, 12, 13, 13, 13, 14, 13, 15, 13);
            }
            case 33 -> {
                base = 22;
                palette = map(0, 0, 1, 1, 2, 3, 3, 3, 4, 5, 5, 5, 6, 1, 7, 8, 8, 5, 9, 9, 10, 10, 11, 11, 12, 13, 13, 13, 14, 11, 15, 11);
            }
            default -> {
                base = 12;
                palette = map(0, 0, 1, 9, 2, 11, 3, 11, 4, 11, 5, 13, 6, 3, 7, 15, 8, 7, 9, 9, 10, 10, 11, 11, 12, 15, 13, 15, 14, 11, 15, 15);
            }
        }
        byte[] src = null;
        List<byte[]> list = armyBank(base / 5);
        int idx = (base % 5) * 3;
        if (idx < list.size()) {
            src = list.get(idx);
        }
        if (src == null) {
            src = findSprite(0, 6);
        }
        return src == null ? null : Sprite.indexed(recolor(src, palette));
    }

    private static int[] map(int... pairs) {
        int[] m = new int[16];
        for (int i = 0; i < 16; i++) {
            m[i] = i;
        }
        for (int i = 0; i + 1 < pairs.length; i += 2) {
            m[pairs[i]] = pairs[i + 1];
        }
        m[10] = 10;
        return m;
    }

    private static byte[] recolor(byte[] src, int[] palette) {
        byte[] out = src.clone();
        for (int i = 0; i < out.length; i++) {
            int idx = out[i] & 0xFF;
            if (idx < 16 && idx != 10) {
                out[i] = (byte) palette[idx];
            }
        }
        return out;
    }
}
