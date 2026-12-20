package core.legacy;

import java.nio.charset.Charset;

/** KB2.FNT: 240 символов 8×8 в кодировке CP866. */
public final class FontDecoder {
    public static final int GLYPHS = 240;
    private final byte[] data;

    public FontDecoder(byte[] file) {
        if (file.length < GLYPHS * 8) {
            throw new IllegalArgumentException("KB2.FNT должен содержать 1920 байт");
        }
        data = file.clone();
    }

    public boolean pixel(int glyph, int x, int y) {
        return (data[glyph * 8 + y] & 0x80 >> x) != 0;
    }

    /** Коды глифов строки; символы вне шрифта заменяются ближайшими. */
    public static byte[] encode(String text) {
        byte[] out = text.replace('ё', 'е').replace('Ё', 'Е').replace('—', '-').replace('–', '-')
                .replace("…", "...").replace('«', '"').replace('»', '"').getBytes(Charset.forName("IBM866"));
        for (int i = 0; i < out.length; i++) {
            if ((out[i] & 0xFF) >= GLYPHS) {
                out[i] = '?';
            }
        }
        return out;
    }
}
