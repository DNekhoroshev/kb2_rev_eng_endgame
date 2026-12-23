package core.legacy;

import com.google.gson.Gson;
import com.google.gson.reflect.TypeToken;
import core.model.Ability;
import core.model.TroopType;

import java.io.IOException;
import java.io.InputStreamReader;
import java.io.Reader;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.EnumSet;
import java.util.List;

/** Записи TTroop (18 байт): таблица войск из KB2.EXE и МУРЛАНТЫ из сейва. */
public final class TroopRecords {
    private static final int EXE_TABLE = 0x1B6A0 + 0x126;
    private static final int RECORD = 18;
    public static final int ORIGINAL_TYPES = 25;

    private TroopRecords() {
    }

    /** 25 оригинальных типов войск из таблицы /legacy/troops.json (извлечена из KB2.EXE). */
    public static List<TroopType> load() throws IOException {
        try (Reader r = new InputStreamReader(LegacyResources.open("troops.json"), StandardCharsets.UTF_8)) {
            return new Gson().fromJson(r, new TypeToken<List<TroopType>>() {
            }.getType());
        }
    }

    /** 25 оригинальных типов войск из таблицы DS:0126 в KB2.EXE. */
    public static List<TroopType> fromExe(Path exe) throws IOException {
        return fromExeBytes(Files.readAllBytes(exe));
    }

    public static List<TroopType> fromExeBytes(byte[] bytes) throws IOException {
        if (bytes.length < EXE_TABLE + RECORD * ORIGINAL_TYPES) {
            throw new IOException("KB2.EXE слишком короткий: " + bytes.length + " байт");
        }
        List<TroopType> out = new ArrayList<>();
        for (int t = 0; t < ORIGINAL_TYPES; t++) {
            byte[] r = new byte[RECORD];
            System.arraycopy(bytes, EXE_TABLE + t * RECORD, r, 0, RECORD);
            out.add(parse(t, r));
        }
        return out;
    }

    static TroopType murlant(LegacySave save, int id) {
        int ds = 0xCF3C + id * RECORD;
        byte[] r = new byte[RECORD];
        for (int i = 0; i < RECORD; i++) {
            r[i] = (byte) save.u8(ds + i);
        }
        return parse(id, r);
    }

    private static TroopType parse(int id, byte[] r) {
        ByteBuffer b = ByteBuffer.wrap(r).order(ByteOrder.LITTLE_ENDIAN);
        String name = new String(r, 1, Math.min(r[0] & 0xFF, 9), LegacySave.CP866);
        int cost = b.getShort(10) & 0xFFFF;
        int moves = r[12] & 0xFF;
        int flags = r[13] & 0xFF;
        int hp = Math.max(1, b.getShort(14) & 0xFFFF);
        int attack = b.getShort(16) & 0xFFFF;
        boolean murlant = id >= ORIGINAL_TYPES;
        int shield = id == 23 ? 6 : id == 24 || murlant ? 4 : 0;
        return new TroopType(id, name, murlant ? 10 : cost, moves, (flags & 0x80) != 0, flags >> 5 & 3, flags & 31,
                hp, attack, shield, murlant ? cost & 0xFF : 0, abilities(id), murlant ? cost >>> 8 : 0);
    }

    private static EnumSet<Ability> abilities(int id) {
        EnumSet<Ability> a = EnumSet.noneOf(Ability.class);
        switch (id) {
            case 12 -> a.add(Ability.GROWS_BY_KILLS);
            case 15 -> a.add(Ability.POISON);
            case 17 -> a.add(Ability.VAMPIRIC);
            case 19 -> a.addAll(EnumSet.of(Ability.MIN_ONE_KILL, Ability.POISON_IMMUNE, Ability.VAMPIRE_IMMUNE));
            case 21 -> a.add(Ability.ALWAYS_MAX);
            case 22 -> a.addAll(EnumSet.of(Ability.HALVING, Ability.POISON_IMMUNE));
            case 23 -> a.addAll(EnumSet.of(Ability.TRIPLE_DAMAGE, Ability.POISON_IMMUNE));
            default -> {
                if (id >= ORIGINAL_TYPES) {
                    a.add(Ability.MURLANT);
                }
            }
        }
        return a;
    }
}
