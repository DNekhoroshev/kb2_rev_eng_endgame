package core.view;

import com.badlogic.gdx.graphics.Pixmap;
import core.legacy.FontDecoder;

import java.nio.ByteBuffer;
import java.util.ArrayList;
import java.util.List;

/** Экранный буфер 640×350: EGA-спрайты (индексы палитры), PNG-спрайты и шрифт KB2.FNT. */
public final class Canvas {
    public static final int W = 640;
    public static final int H = 350;
    public static final int TRANSPARENT = 10;
    public static final int[] EGA = {
            0x000000, 0x0000AA, 0x00AA00, 0x00AAAA, 0xAA0000, 0xAA00AA, 0xAA5500, 0xAAAAAA,
            0x555555, 0x5555FF, 0x55FF55, 0x55FFFF, 0xFF5555, 0xFF55FF, 0xFFFF55, 0xFFFFFF
    };
    public static final int BLACK = 0x000000;
    public static final int WHITE = 0xFFFFFF;
    public static final int YELLOW = 0xFFFF55;
    public static final int RED = 0xFF5555;
    public static final int CYAN = 0x55FFFF;
    public static final int GREEN = 0x55FF55;
    public static final int GRAY = 0xAAAAAA;
    public static final int DARK_BLUE = 0x0000AA;
    public static final int DARK_GRAY = 0x555555;

    private final int[] pixels = new int[W * H];
    private final FontDecoder font;

    public Canvas(FontDecoder font) {
        this.font = font;
    }

    public void clear(int rgb) {
        java.util.Arrays.fill(pixels, rgb & 0xFFFFFF);
    }

    int rgbAt(int x, int y) {
        return pixels[y * W + x];
    }

    public void fillRect(int x, int y, int w, int h, int rgb) {
        int x0 = Math.max(0, x);
        int y0 = Math.max(0, y);
        int x1 = Math.min(W, x + w);
        int y1 = Math.min(H, y + h);
        int c = rgb & 0xFFFFFF;
        for (int yy = y0; yy < y1; yy++) {
            int row = yy * W;
            for (int xx = x0; xx < x1; xx++) {
                pixels[row + xx] = c;
            }
        }
    }

    public void rect(int x, int y, int w, int h, int rgb) {
        fillRect(x, y, w, 1, rgb);
        fillRect(x, y + h - 1, w, 1, rgb);
        fillRect(x, y, 1, h, rgb);
        fillRect(x + w - 1, y, 1, h, rgb);
    }

    public void blitIndexed(byte[] src, int sw, int sh, int dx, int dy, int dw, int dh, boolean transparent) {
        blitIndexed(src, sw, sh, dx, dy, dw, dh, transparent, false, 15);
    }

    /** Индикаторы карты по FUN_2549_089a используют только выбранные плоскости EGA. */
    void blitIndicator(Assets.Sprite sprite, int x, int y, int mask) {
        if (sprite != null) {
            blitIndexed(sprite.indexed(), sprite.width(), sprite.height(), x, y,
                    sprite.width(), sprite.height(), false, false, mask);
        }
    }

    private void blitIndexed(byte[] src, int sw, int sh, int dx, int dy, int dw, int dh,
                             boolean transparent, boolean mirror, int mask) {
        if (src == null || dw <= 0 || dh <= 0) {
            return;
        }
        for (int py = 0; py < dh; py++) {
            int y = dy + py;
            if (y < 0 || y >= H) {
                continue;
            }
            int sy = py * sh / dh;
            for (int px = 0; px < dw; px++) {
                int x = dx + px;
                if (x < 0 || x >= W) {
                    continue;
                }
                int sx = (mirror ? dw - 1 - px : px) * sw / dw;
                int idx = src[sy * sw + sx] & 0xFF;
                if (idx > 15 || (transparent && idx == TRANSPARENT)) {
                    continue;
                }
                pixels[y * W + x] = EGA[idx & mask];
            }
        }
    }

    public void blitRgb(int[] argb, int sw, int sh, int dx, int dy, int dw, int dh) {
        blitRgb(argb, sw, sh, dx, dy, dw, dh, false);
    }

    private void blitRgb(int[] argb, int sw, int sh, int dx, int dy, int dw, int dh, boolean mirror) {
        if (argb == null || dw <= 0 || dh <= 0) {
            return;
        }
        for (int py = 0; py < dh; py++) {
            int y = dy + py;
            if (y < 0 || y >= H) {
                continue;
            }
            int sy = py * sh / dh;
            for (int px = 0; px < dw; px++) {
                int x = dx + px;
                if (x < 0 || x >= W) {
                    continue;
                }
                int sx = (mirror ? dw - 1 - px : px) * sw / dw;
                int p = argb[sy * sw + sx];
                if ((p >>> 24) == 0) {
                    continue;
                }
                pixels[y * W + x] = p & 0xFFFFFF;
            }
        }
    }

    public void blitSprite(Assets.Sprite sprite, int dx, int dy, int dw, int dh, boolean transparent) {
        blitSprite(sprite, dx, dy, dw, dh, transparent, false);
    }

    void blitSprite(Assets.Sprite sprite, int dx, int dy, int dw, int dh, boolean transparent, boolean mirror) {
        if (sprite == null) {
            return;
        }
        if (sprite.indexed() != null) {
            blitIndexed(sprite.indexed(), sprite.width(), sprite.height(), dx, dy, dw, dh, transparent, mirror, 15);
        } else if (sprite.rgb() != null) {
            blitRgb(sprite.rgb(), sprite.width(), sprite.height(), dx, dy, dw, dh, mirror);
        }
    }

    /** FUN_2549_0425: добавляет цветовые плоскости только под непрозрачными пикселями отряда. */
    void blitSilhouette(Assets.Sprite sprite, int dx, int dy, boolean mirror, int mask) {
        if (sprite == null) {
            return;
        }
        int w = sprite.width();
        for (int y = Math.max(0, -dy); y < Math.min(sprite.height(), H - dy); y++) {
            for (int x = Math.max(0, -dx); x < Math.min(w, W - dx); x++) {
                int src = y * w + (mirror ? w - 1 - x : x);
                boolean solid = sprite.indexed() != null
                        ? sprite.indexed()[src] != TRANSPARENT : (sprite.rgb()[src] >>> 24) != 0;
                if (solid) {
                    pixels[(dy + y) * W + dx + x] |= EGA[mask];
                }
            }
        }
    }

    public void text(String text, int x, int y, int rgb) {
        textScaled(text, x, y, rgb, 1);
    }

    public void textScaled(String text, int x, int y, int rgb, int scale) {
        if (text == null || text.isEmpty()) {
            return;
        }
        byte[] encoded = FontDecoder.encode(text);
        int c = rgb & 0xFFFFFF;
        for (int i = 0; i < encoded.length; i++) {
            int glyph = encoded[i] & 0xFF;
            if (glyph >= FontDecoder.GLYPHS) {
                continue;
            }
            int gx = x + i * 8 * scale;
            for (int py = 0; py < 8; py++) {
                for (int px = 0; px < 8; px++) {
                    if (font.pixel(glyph, px, py)) {
                        fillRect(gx + px * scale, y + py * scale, scale, scale, c);
                    }
                }
            }
        }
    }

    public int textWidth(String text, int scale) {
        return text == null ? 0 : FontDecoder.encode(text).length * 8 * scale;
    }

    public void textCenter(String text, int y, int rgb) {
        text(text, (W - textWidth(text, 1)) / 2, y, rgb);
    }

    public void textCenterScaled(String text, int y, int rgb, int scale) {
        textScaled(text, (W - textWidth(text, scale)) / 2, y, rgb, scale);
    }

    /** Рисует строку с переносами по словам; возвращает следующую координату Y. */
    public int paragraph(String text, int x, int y, int maxChars, int lineHeight, int rgb, int maxLines) {
        if (text == null || text.isEmpty()) {
            return y;
        }
        List<String> lines = wrap(text, maxChars);
        for (int i = 0; i < lines.size() && i < maxLines; i++) {
            text(lines.get(i), x, y, rgb);
            y += lineHeight;
        }
        return y;
    }

    public static List<String> wrap(String text, int maxChars) {
        List<String> lines = new ArrayList<>();
        for (String para : text.split("\n")) {
            if (para.isEmpty()) {
                lines.add("");
                continue;
            }
            StringBuilder line = new StringBuilder();
            for (String word : para.split(" ")) {
                while (word.length() > maxChars) {
                    int take = maxChars - line.length() - (line.length() > 0 ? 1 : 0);
                    if (take > 0) {
                        if (line.length() > 0) {
                            line.append(' ');
                        }
                        line.append(word, 0, take);
                        lines.add(line.toString());
                        line.setLength(0);
                        word = word.substring(take);
                    } else {
                        lines.add(line.toString());
                        line.setLength(0);
                    }
                }
                if (line.length() == 0) {
                    line.append(word);
                } else if (line.length() + 1 + word.length() <= maxChars) {
                    line.append(' ').append(word);
                } else {
                    lines.add(line.toString());
                    line.setLength(0);
                    line.append(word);
                }
            }
            if (line.length() > 0) {
                lines.add(line.toString());
            }
        }
        return lines;
    }

    public void present(Pixmap pixmap) {
        ByteBuffer buf = pixmap.getPixels();
        buf.position(0);
        for (int rgb : pixels) {
            buf.put((byte) ((rgb >> 16) & 0xFF));
            buf.put((byte) ((rgb >> 8) & 0xFF));
            buf.put((byte) (rgb & 0xFF));
            buf.put((byte) 0xFF);
        }
        buf.position(0);
    }
}
