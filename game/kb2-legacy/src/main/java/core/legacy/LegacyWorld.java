package core.legacy;

import java.util.ArrayList;
import java.util.List;

/** Мир оригинала из сейва: карты, замки, города, жилища, армии. На Мальгримию не влияет. */
public record LegacyWorld(byte[][][] maps, List<Castle> castles, List<Town> towns, List<Dwelling> dwellings,
                          List<MapArmy> armies) {

    public record Castle(int continent, int x, int y, int nameIndex, boolean own, int[] types, int[] counts,
                         int value) {
    }

    public record Town(int continent, int x, int y, int nameIndex, int spell) {
    }

    public record Dwelling(int continent, int x, int y, int type, int available) {
    }

    public record MapArmy(int continent, int x, int y, int[] types, int[] counts) {
    }

    public static LegacyWorld read(LegacySave s) {
        byte[][][] maps = new byte[5][66][66];
        List<Castle> castles = new ArrayList<>();
        List<Town> towns = new ArrayList<>();
        List<Dwelling> dwellings = new ArrayList<>();
        List<MapArmy> armies = new ArrayList<>();
        for (int c = 1; c <= 5; c++) {
            for (int x = 0; x < 66; x++) {
                for (int y = 0; y < 66; y++) {
                    maps[c - 1][x][y] = (byte) s.u8(0x70EE + (c - 1) * 0x1104 + x * 66 + y);
                }
            }
            for (int k = 1; k <= 5; k++) {
                int a = 0xC578 + c * 0x73 + k * 0x17;
                castles.add(new Castle(c, s.u8(a), s.u8(a + 1), s.u8(a + 2), s.u8(a + 3) == 1, bytes(s, a + 4),
                        words(s, a + 9), s.i32(a + 19)));
                int t = 0xC812 + c * 0x28 + k * 8;
                towns.add(new Town(c, s.u8(t), s.u8(t + 1), s.u8(t + 2), s.u8(t + 3)));
            }
            for (int k = 0; k < 8; k++) {
                int d = 0xC8E2 + c * 0x28 + k * 5;
                dwellings.add(new Dwelling(c, s.u8(d), s.u8(d + 1), s.u8(d + 2), s.u16(d + 3)));
            }
            for (int k = 0; k < 21; k++) {
                int a = 0xC86D + c * 0x165 + k * 0x11;
                if (s.u8(a) != 0xFF) {
                    armies.add(new MapArmy(c, s.u8(a), s.u8(a + 1), bytes(s, a + 2), words(s, a + 7)));
                }
            }
        }
        return new LegacyWorld(maps, castles, towns, dwellings, armies);
    }

    private static int[] bytes(LegacySave s, int ds) {
        int[] out = new int[5];
        for (int i = 0; i < 5; i++) {
            out[i] = s.u8(ds + i);
        }
        return out;
    }

    private static int[] words(LegacySave s, int ds) {
        int[] out = new int[5];
        for (int i = 0; i < 5; i++) {
            out[i] = s.u16(ds + i * 2);
        }
        return out;
    }
}
