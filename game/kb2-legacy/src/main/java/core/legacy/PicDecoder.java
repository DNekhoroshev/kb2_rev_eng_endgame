package core.legacy;

import java.util.ArrayList;
import java.util.List;

/** Графика EGA из *.PIC: результат — индексы палитры 0…15 построчно (docs/assets_format.md §1–2). */
public final class PicDecoder {
    public static final int SCREEN_WIDTH = 640;
    public static final int SCREEN_HEIGHT = 350;
    public static final int TILE_WIDTH = 96;
    public static final int TILE_HEIGHT = 60;
    public static final int TRANSPARENT = 10;
    private static final int SCREEN_PLANE = SCREEN_WIDTH / 8 * SCREEN_HEIGHT;
    private static final int TILE_PLANE = TILE_WIDTH / 8 * TILE_HEIGHT;

    private PicDecoder() {
    }

    /** Полноэкранная картинка: 4 плоскости (3,2,1,0) с RLE. */
    public static byte[] screen(byte[] file) {
        byte[] pixels = new byte[SCREEN_WIDTH * SCREEN_HEIGHT];
        int pos = 0;
        for (int plane = 3; plane >= 0; plane--) {
            int size = word(file, pos);
            pos += 2;
            byte[] data = new byte[SCREEN_PLANE];
            if (size >= SCREEN_PLANE) {
                System.arraycopy(file, pos, data, 0, SCREEN_PLANE);
            } else {
                int out = 0;
                for (int i = pos; i < pos + size; ) {
                    int b = file[i] & 0xFF;
                    if (b == 0x00 || b == 0xFF) {
                        int count = word(file, i + 1);
                        for (int k = 0; k < count && out < SCREEN_PLANE; k++) {
                            data[out++] = (byte) b;
                        }
                        i += 3;
                    } else {
                        if (out < SCREEN_PLANE) {
                            data[out++] = (byte) b;
                        }
                        i++;
                    }
                }
            }
            pos += size;
            merge(pixels, data, 0, plane);
        }
        return pixels;
    }

    /** Банк спрайтов 96×60 без заголовка, по 2880 байт на спрайт. */
    public static List<byte[]> sprites(byte[] file) {
        List<byte[]> out = new ArrayList<>();
        for (int base = 0; base + 4 * TILE_PLANE <= file.length; base += 4 * TILE_PLANE) {
            byte[] pixels = new byte[TILE_WIDTH * TILE_HEIGHT];
            for (int i = 0; i < 4; i++) {
                merge(pixels, file, base + i * TILE_PLANE, 3 - i);
            }
            out.add(pixels);
        }
        return out;
    }

    private static void merge(byte[] pixels, byte[] data, int offset, int plane) {
        for (int i = 0; i < pixels.length / 8; i++) {
            int bits = data[offset + i] & 0xFF;
            for (int b = 0; b < 8; b++) {
                if ((bits & 0x80 >> b) != 0) {
                    pixels[i * 8 + b] |= (byte) (1 << plane);
                }
            }
        }
    }

    private static int word(byte[] f, int i) {
        return f[i] & 0xFF | (f[i + 1] & 0xFF) << 8;
    }
}
