package core.campaign.malgrimia;

import core.legacy.ImportedGame;
import core.model.TroopCatalog;
import core.model.TroopType;
import core.model.battle.Battle;
import org.junit.jupiter.api.Test;

import java.io.IOException;
import java.util.List;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNotNull;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

class CampaignContentTest {

    @Test
    void contentLoadsMapTroopsAndGarrisons() {
        Content c = Content.load();
        assertNotNull(c.map());
        assertEquals(66, c.map().width());
        assertEquals(66, c.map().height());
        assertEquals(66, c.map().rows().size());
        assertEquals(10, c.map().start().x());
        assertEquals(61, c.map().start().y());
        assertEquals(19, c.map().objects().size());
        assertEquals(5, c.troops().size());
        assertEquals("НАЯДЫ", c.troops().getFirst().name());
        assertTrue(c.balance().garrisons().containsKey("T3"));
        assertTrue(c.balance().garrisons().get("T3").undin());
        assertEquals(52, c.balance().weeks());
        assertEquals(15000, c.balance().minScale());
    }

    @Test
    void entryGateRejectsDimaWithoutFiveParts() throws IOException {
        ImportedGame g = TestSupport.dima();
        List<String> missing = EntryGate.missing(g);
        assertEquals(List.of("частей древней карты 2 из 5"), missing);
        assertThrows(IllegalStateException.class,
                () -> Campaign.start(g, Content.load(), TestSupport.originalTroops(), 1, false, null));
    }

    @Test
    void gateAcceptsCompleteMapOnGameDifficulty() throws IOException {
        ImportedGame g = TestSupport.dima();
        g.hero().authority = 41000;
        boolean[] met = {true, true, true, true, true};
        boolean[] taken = {true, true, true, true, true};
        ImportedGame complete = new ImportedGame(g.hero(), new core.model.AncientMap(5, met, taken), 3,
                g.hostState(), g.openedContinents(), g.legacyWeeks(), g.troopOfWeek(), g.murlants(), g.save());
        assertTrue(EntryGate.missing(complete).isEmpty());
        Campaign c = Campaign.start(complete, Content.load(), TestSupport.originalTroops(), 1, false, null);
        assertFalse(c.state().trial);
        assertEquals(41000, c.scale());
    }

    @Test
    void trialModeAllowsAnyValidSave() throws IOException {
        ImportedGame g = TestSupport.dima();
        Campaign c = Campaign.start(g, Content.load(), TestSupport.originalTroops(), 1, true, null);
        assertTrue(c.state().trial);
        assertEquals(21301, c.scale());
        assertEquals(10, c.x());
        assertEquals(61, c.y());
        assertEquals(52, c.weeksLeft());
        assertEquals(200, c.dayPoints());
    }

    @Test
    void townsStandOnTheShore() throws IOException {
        Campaign c = Campaign.start(TestSupport.dima(), Content.load(), TestSupport.originalTroops(), 1, true, null);
        for (String id : List.of("A", "B")) {
            Content.MapObject town = c.object("town", id);
            assertNotNull(town);
            boolean nearWater = false;
            for (int dx = -1; dx <= 1; dx++) {
                for (int dy = -1; dy <= 1; dy++) {
                    if (dx == 0 && dy == 0) {
                        continue;
                    }
                    int code = c.tileAt(town.x() + dx, town.y() + dy);
                    if (code >= 0x30 && code <= 0x3F) {
                        nearWater = true;
                    }
                }
            }
            assertTrue(nearWater, "город " + id + " должен стоять на берегу у воды");
        }
    }

    @Test
    void townsHaveWorkerStockAndMarketSpread() {
        Content c = Content.load();
        for (Content.MapObject o : c.map().objects()) {
            if ("town".equals(o.type())) {
                assertNotNull(o.workers(), "запас работников " + o.id());
                assertEquals(4, o.workers().length, o.id());
                assertNotNull(o.marketSpread(), "разброс цен " + o.id());
                assertEquals(7, o.marketSpread().length, o.id());
                for (int s : o.marketSpread()) {
                    assertTrue(s >= 20 && s <= 80, "разброс цен " + o.id() + ": " + s);
                }
            } else {
                assertNull(o.workers(), o.type() + ":" + o.id());
                assertNull(o.marketSpread(), o.type() + ":" + o.id());
            }
        }
    }

    @Test
    void scaleNeverBelowMinimum() throws IOException {
        ImportedGame g = TestSupport.dima();
        g.hero().authority = 1000;
        Campaign c = Campaign.start(g, Content.load(), TestSupport.originalTroops(), 1, true, null);
        assertEquals(15000, c.scale());
    }

    @Test
    void garrisonsMatchDesignTableAt41000() throws IOException {
        Content c = Content.load();
        ImportedGame g = TestSupport.dima();
        TroopCatalog cat = TestSupport.catalog(c, g);
        long a0 = 41000;

        assertEquals(List.of(931, 341, 136, 157, 46), counts(Garrisons.build(c, "G1", a0, cat)));
        assertEquals(List.of(351, 260, 1118, 81, 54), counts(Garrisons.build(c, "G2", a0, cat)));
        assertEquals(List.of(478, 71, 286, 68, 43), counts(Garrisons.build(c, "G3", a0, cat)));
        assertEquals(List.of(51, 239, 49, 61, 23), counts(Garrisons.build(c, "G4", a0, cat)));
        assertEquals(List.of(29, 52, 123, 141, 35), counts(Garrisons.build(c, "T1", a0, cat)));
        assertEquals(List.of(16, 45, 29, 52, 27), counts(Garrisons.build(c, "T2", a0, cat)));
        assertEquals(List.of(13, 1, 41, 26, 46), counts(Garrisons.build(c, "T3", a0, cat)));
    }

    @Test
    void undinStatsScaleWithA0() throws IOException {
        Content c = Content.load();
        ImportedGame g = TestSupport.dima();
        TroopCatalog cat = TestSupport.catalog(c, g);
        List<Battle.Enemy> t3 = Garrisons.build(c, "T3", 41000, cat);
        Battle.Enemy undin = t3.stream().filter(e -> e.type().id() == UndinBoss.UNDIN).findFirst().orElseThrow();
        assertEquals(1, undin.count());
        assertEquals((int) (1.8 * 41000), undin.type().hp());
        assertEquals((int) (0.45 * 41000), undin.type().attack());
        assertEquals(1, undin.type().shield());
        assertTrue(undin.type().has(core.model.Ability.INFECTION_IMMUNE));
        assertTrue(undin.type().has(core.model.Ability.POISON_IMMUNE));
        assertTrue(undin.type().has(core.model.Ability.MIN_KILL_IMMUNE));
        TroopType base = cat.get(UndinBoss.UNDIN);
        assertEquals(1, base.hp());
        assertEquals(1, base.attack());
    }

    private static List<Integer> counts(List<Battle.Enemy> list) {
        return list.stream().map(Battle.Enemy::count).toList();
    }
}
