package core.legacy;

import core.model.Army;
import core.model.Spell;
import core.model.TroopType;
import org.junit.jupiter.api.Test;

import java.io.IOException;
import java.util.List;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

/** Проверка на встроенном TESTSAVE.KB2 (копия DIMA.KB2); ожидания — из docs/malgrimia_design.md §2. */
class SaveImporterTest {

    static ImportedGame testSave() throws IOException {
        return SaveImporter.load(LegacyResources.bytes("TESTSAVE.KB2"));
    }

    @Test
    void срокМурлантовИзМладшегоБайтаБезИзмененияСейва() throws IOException {
        byte[] bytes = LegacyResources.bytes("TESTSAVE.KB2");
        int cost = LegacySave.DATA_OFFSET + 0xD0FE - LegacySave.DATA_DS + 10;
        bytes[cost] = (byte) 201;
        bytes[cost + 1] = 3;
        byte[] original = bytes.clone();
        ImportedGame game = SaveImporter.load(bytes);
        assertEquals(201, game.murlants().getFirst().lifeWeeks());
        assertEquals(3, game.murlants().getFirst().bodyType());
        assertArrayEquals(original, bytes);
        assertArrayEquals(original, game.save().raw());
    }

    @Test
    void importsHeroOfDima() throws IOException {
        ImportedGame g = testSave();
        assertEquals(7_365_614, g.hero().gold);
        assertEquals(48_500, g.hero().weeklyIncome);
        assertEquals(21_301, g.hero().authority);
        assertEquals(0, g.hero().tempAuthority);
        assertEquals(500, g.hero().damageBonus);
        assertEquals(32, g.hero().magicPower);
        assertEquals(32, g.hero().mana);
        assertEquals(0, g.hero().tornadoes);
        assertTrue(g.hero().siegeEngine);
    }

    @Test
    void importsArmyAndSpells() throws IOException {
        ImportedGame g = testSave();
        assertEquals(List.of(new Army.Stack(23, 20), new Army.Stack(18, 144), new Army.Stack(20, 40),
                new Army.Stack(5, 453), new Army.Stack(10, 252)), g.hero().army.stacks());
        assertEquals(50, g.hero().spells.capacity());
        assertEquals(2, g.hero().spells.count(Spell.TO_TOWN));
        assertEquals(35, g.hero().spells.count(Spell.GIVE_MAGIC));
        assertEquals(1, g.hero().spells.count(Spell.TELEPORT));
        assertEquals(1, g.hero().spells.count(Spell.CLONE));
        assertEquals(2, g.hero().spells.count(Spell.FREEZE));
        assertEquals(0, g.hero().spells.count(Spell.LIGHTNING));
    }

    @Test
    void importsWorkersInventoryAndAncientMap() throws IOException {
        ImportedGame g = testSave();
        assertEquals(12, g.hero().workers.carpenters);
        assertEquals(36, g.hero().workers.lumberjacks);
        assertEquals(97, g.hero().workers.stonecutters);
        assertEquals(23, g.hero().workers.diggers);
        assertArrayEquals(new boolean[]{true, true, false, false}, g.hero().inventory.artifacts);
        assertArrayEquals(new boolean[]{false, false, false, true, true, true, true, false},
                g.hero().inventory.ritualSpells);
        assertEquals(2, g.ancientMap().parts());
        assertFalse(g.ancientMap().complete());
        assertArrayEquals(new int[]{100, 100, 2, 3, 100}, g.hostState());
        assertEquals(3, g.difficulty());
        assertEquals(5, g.openedContinents());
        assertEquals(747, g.legacyWeeks());
        assertEquals(15, g.troopOfWeek());
        assertEquals(5, g.murlants().size());
        assertEquals(10, g.murlants().getFirst().hp());
    }

    @Test
    void readsLegacyWorld() throws IOException {
        LegacyWorld w = LegacyWorld.read(new LegacySave(LegacyResources.bytes("TESTSAVE.KB2")));
        assertEquals(25, w.castles().size());
        // ворота замка на карте стоят по координатам из записи замка
        long gates = w.castles().stream()
                .filter(c -> (w.maps()[c.continent() - 1][c.x()][c.y()] & 0xFF) == 0x02 || c.own()).count();
        assertEquals(25, gates);
    }

    @Test
    void rejectsWrongSize() {
        assertThrows(IllegalArgumentException.class, () -> new LegacySave(new byte[100]));
    }

    @Test
    void readsTroopTableFromBundledResource() throws IOException {
        List<TroopType> t = TroopRecords.load();
        assertEquals(25, t.size());
        assertEquals("ДРАКОНЫ", t.get(23).name());
        assertEquals(1000, t.get(23).hp());
        assertEquals(3, t.get(23).retaliations());
        assertTrue(t.get(23).flying());
        assertEquals(20, t.get(5).shots());
        assertEquals(75, t.get(4).cost());
    }

    @Test
    void bundledTroopTableMatchesExe() throws IOException {
        assertEquals(TroopRecords.fromExeBytes(LegacyResources.bytes("KB2.EXE")), TroopRecords.load());
    }

    @Test
    void decodesGraphicsCompletely() throws IOException {
        assertEquals(640 * 350, PicDecoder.screen(LegacyResources.bytes("TITL.PIC")).length);
        assertEquals(16, PicDecoder.sprites(LegacyResources.bytes("SUBJECT1.PIC")).size());
        assertEquals(15, PicDecoder.sprites(LegacyResources.bytes("ARMY0.PIC")).size());
        new FontDecoder(LegacyResources.bytes("KB2.FNT"));
        assertEquals(5, MapsTxtParser.continents().size());
    }

    @Test
    void allOriginalFilesAreBundled() {
        for (String name : List.of("KB2.EXE", "KB2.FNT", "MAPS.TXT", "TESTSAVE.KB2", "troops.json",
                "ARMY0.PIC", "ARMY1.PIC", "ARMY2.PIC", "ARMY3.PIC", "ARMY4.PIC", "ARMY5.PIC",
                "CHARM.PIC", "DESERT.PIC", "ENEMY.PIC", "MONEY.PIC", "MOUNTAIN.PIC", "STATUS.PIC",
                "SUBJECT1.PIC", "SUBJECT2.PIC", "TITL.PIC", "TOWN.PIC", "WATER.PIC", "WOOD.PIC", "YOULOSE.PIC")) {
            assertTrue(LegacyResources.exists(name), "нет ресурса " + name);
        }
    }
}
