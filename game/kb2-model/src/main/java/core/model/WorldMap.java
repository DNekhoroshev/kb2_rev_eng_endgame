package core.model;

/** Карта 66×66, хранится по столбцам [x][y], код тайла = (bank&lt;&lt;4)|index. */
public final class WorldMap {
    public static final int SIZE = 66;

    public static final int GRASS = 0x00;
    public static final int CASTLE_LEFT = 0x01;
    public static final int CASTLE_GATE = 0x02;
    public static final int CASTLE_RIGHT = 0x03;
    public static final int BRIDGE = 0x04;
    public static final int TOWN = 0x07;
    public static final int DWELLING = 0x08;
    public static final int CHEST = 0x0A;
    /** Корабль героя у берега (оригинальный тайл 0x0E, ставится из города). */
    public static final int SHIP = 0x0E;
    public static final int DESERT = 0x2F;
    public static final int WATER = 0x3F;
    public static final int FOREST = 0x4F;
    public static final int MOUNTAIN = 0x5F;
    /** Чёрная скала Мальгримии: работниками не пробивается. */
    public static final int BLACK_ROCK = 0x90;
    /** Запертые врата Тёмного замка. */
    public static final int LOCKED_GATE = 0x91;
    /** Омут на месте будущего моста: плотники здесь не строят. */
    public static final int DEEP_WATER = 0x93;

    private final byte[][] tiles = new byte[SIZE][SIZE];

    public int get(int x, int y) {
        return inside(x, y) ? tiles[x][y] & 0xFF : WATER;
    }

    public void set(int x, int y, int code) {
        tiles[x][y] = (byte) code;
    }

    public static boolean inside(int x, int y) {
        return x >= 0 && y >= 0 && x < SIZE && y < SIZE;
    }

    public static int bank(int code) {
        return code >> 4;
    }

    /** Банк рельефа с учётом омута (рисуется и стыкуется как вода). */
    private int terrain(int x, int y) {
        int code = get(x, y);
        return code == DEEP_WATER ? bank(WATER) : bank(code);
    }

    /** Маска соседей того же банка: 1 север, 2 юг, 4 запад, 8 восток (FUN_25ef_0ca5). */
    public void autotile(int x, int y) {
        int code = get(x, y);
        int bank = bank(code);
        if (bank < 2 || bank > 5) {
            return;
        }
        int mask = (same(x, y - 1, bank) ? 1 : 0) | (same(x, y + 1, bank) ? 2 : 0)
                | (same(x - 1, y, bank) ? 4 : 0) | (same(x + 1, y, bank) ? 8 : 0);
        set(x, y, bank << 4 | mask);
    }

    public void autotileAround(int x, int y) {
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (inside(x + dx, y + dy)) {
                    autotile(x + dx, y + dy);
                }
            }
        }
    }

    public void autotileAll() {
        for (int x = 0; x < SIZE; x++) {
            for (int y = 0; y < SIZE; y++) {
                autotile(x, y);
            }
        }
    }

    private boolean same(int x, int y, int bank) {
        return !inside(x, y) || terrain(x, y) == bank;
    }
}
