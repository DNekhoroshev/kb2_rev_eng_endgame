package core.legacy;

import core.model.AncientMap;
import core.model.Army;
import core.model.Hero;
import core.model.Inventory;
import core.model.Spell;

import java.io.IOException;
import java.nio.file.Path;
import java.util.stream.IntStream;

/** Импорт сейва по маппингу из docs/malgrimia_design.md §2. */
public final class SaveImporter {
    private SaveImporter() {
    }

    public static ImportedGame load(Path file) throws IOException {
        return convert(LegacySave.read(file));
    }

    public static ImportedGame load(byte[] bytes) {
        return convert(new LegacySave(bytes));
    }

    public static ImportedGame convert(LegacySave s) {
        Hero h = new Hero();
        h.gold = s.i32(0x70DA);
        h.weeklyIncome = s.i32(0xD17E);
        h.authority = s.i32(0xD166);
        h.tempAuthority = s.i32(0xD16A);
        h.damageBonus = s.u16(0xD16E);
        h.magicPower = s.u8(0xD170);
        h.mana = s.u8(0xD171);
        h.tornadoes = s.u8(0xD18A);
        h.siegeEngine = s.flag(0x6FDE);

        h.spells.setCapacity(s.u8(0x70E8));
        for (Spell spell : Spell.values()) {
            h.spells.setCount(spell, s.u8(0xD158 + spell.ordinal()));
        }

        for (int i = 0; i < Army.SIZE; i++) {
            int type = s.u8(0xD0E0 + i * 3);
            // пустой слот — это type >= 100 (или мусор), а не count = 0
            if (type < 30) {
                h.army.set(i, new Army.Stack(type, s.u16(0xD0E1 + i * 3)));
            }
        }

        h.workers.carpenters = s.u16(0x70DE);
        h.workers.lumberjacks = s.u16(0x70E0);
        h.workers.stonecutters = s.u16(0x70E2);
        h.workers.diggers = s.u16(0x70E4);

        for (int i = 0; i < Inventory.ARTIFACT_TILES.length; i++) {
            h.inventory.artifacts[i] = s.u8(0x70CD + i * 2) != 0;
        }
        for (int i = 0; i < h.inventory.ritualSpells.length; i++) {
            h.inventory.ritualSpells[i] = s.flag(0x6FCC + i);
        }

        boolean[] met = new boolean[AncientMap.TOTAL];
        boolean[] taken = new boolean[AncientMap.TOTAL];
        for (int c = 0; c < AncientMap.TOTAL; c++) {
            met[c] = (s.u8(0xD174 + c) & 1) != 0;
            taken[c] = (s.u8(0xD174 + c) & 2) != 0;
        }

        return new ImportedGame(h, new AncientMap(s.u8(0xD184), met, taken), s.u8(0x70E9),
                IntStream.range(0, 5).map(c -> s.u8(0x7098 + c)).toArray(), s.u8(0x70EB), s.u16(0xD182),
                s.u8(0xD172),
                IntStream.range(25, 30).mapToObj(t -> TroopRecords.murlant(s, t)).toList(), s);
    }
}
