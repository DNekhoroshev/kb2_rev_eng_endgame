package core.legacy;

import java.io.IOException;
import java.nio.charset.Charset;
import java.nio.file.Files;
import java.nio.file.Path;

/**
 * Сырой сейв {@code *.KB2} / {@code KB2.DAT}: 2727 байт битовых флагов (DS:1AAC…) и 25002 байта данных
 * (DS:6FE2…D18B). Файл хранится целиком, чтобы неразобранные поля не терялись.
 */
public final class LegacySave {
    public static final int SIZE = 27729;
    static final int DATA_OFFSET = 2727;
    static final int DATA_DS = 0x6FE2;
    static final int FLAGS_DS = 0x1AAC;
    static final Charset CP866 = Charset.forName("IBM866");

    private final byte[] raw;

    public LegacySave(byte[] bytes) {
        if (bytes.length != SIZE) {
            throw new IllegalArgumentException(
                    "Это не сейв King's Bounty 2: размер " + bytes.length + " байт вместо " + SIZE);
        }
        raw = bytes.clone();
    }

    public static LegacySave read(Path file) throws IOException {
        return new LegacySave(Files.readAllBytes(file));
    }

    public byte[] raw() {
        return raw.clone();
    }

    private static int off(int ds) {
        return DATA_OFFSET + ds - DATA_DS;
    }

    public int u8(int ds) {
        return raw[off(ds)] & 0xFF;
    }

    public int u16(int ds) {
        return u8(ds) | u8(ds + 1) << 8;
    }

    public int i32(int ds) {
        return u16(ds) | u16(ds + 2) << 16;
    }

    public boolean flag(int ds) {
        int bit = ds - FLAGS_DS;
        return (raw[bit >> 3] >> (bit & 7) & 1) != 0;
    }

    /** ShortString: байт длины и символы CP866. */
    public String text(int ds, int maxLength) {
        return new String(raw, off(ds) + 1, Math.min(u8(ds), maxLength), CP866);
    }
}
