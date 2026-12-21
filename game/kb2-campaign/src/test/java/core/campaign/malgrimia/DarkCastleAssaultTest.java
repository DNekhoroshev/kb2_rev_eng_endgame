package core.campaign.malgrimia;

import com.google.gson.Gson;
import com.google.gson.JsonParser;
import core.legacy.ImportedGame;
import core.model.AncientMap;
import core.model.Army;
import core.model.Spell;
import core.model.battle.AutoPlayer;
import core.model.battle.Battle;
import core.model.battle.BattleStack;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.io.TempDir;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;

import static org.junit.jupiter.api.Assertions.*;

class DarkCastleAssaultTest {
    private static Campaign atGate(int stage, Path file) throws IOException {
        Content content = Content.load();
        Campaign c = TestSupport.strongCampaign(content, 1993, file, true);
        Content.MapObject castle = c.object("castle", "C");
        c.state().x = castle.x();
        c.state().y = castle.y() + 1;
        Seals.ALL.forEach(c::grantSeal);
        c.state().castleStage = stage;
        // После загрузки с этим зерном первый ход принадлежит герою.
        return Campaign.resume(c.state(), content, 42, file);
    }

    @Test
    void режимПоходаНеВлияетНаПорядокШтурма() throws IOException {
        for (boolean trial : new boolean[]{false, true}) {
            ImportedGame g = TestSupport.dima();
            boolean[] all = {true, true, true, true, true};
            ImportedGame complete = new ImportedGame(g.hero(), new AncientMap(5, all, all), 3, g.hostState(),
                    g.openedContinents(), g.legacyWeeks(), g.troopOfWeek(), g.murlants(), g.save());
            Campaign c = Campaign.start(complete, Content.load(), TestSupport.originalTroops(), 42, trial, null);
            assertTrue(c.mapAvailable());
            assertFalse(c.awaitingReorder());
            assertEquals("T1", c.nextCastleStage());
            for (int stage = 1; stage <= 2; stage++) {
                c.state().castleStage = stage;
                assertFalse(c.mapAvailable());
                assertTrue(c.awaitingReorder());
                assertEquals("T" + (stage + 1), c.nextCastleStage());
                c.state().defeat = true;
                assertFinished(c);
                c.state().defeat = false;
            }
            c.state().castleStage = 3;
            c.state().victory = true;
            assertFinished(c);
        }
    }

    private static void assertFinished(Campaign c) {
        assertTrue(c.over());
        assertFalse(c.mapAvailable());
        assertFalse(c.awaitingReorder());
        assertNull(c.nextCastleStage());
        assertFalse(c.swapSlots(0, 5));
        assertThrows(IllegalStateException.class, c::beginCastleBattle);
        assertThrows(IllegalStateException.class, () -> c.beginGarrisonBattle("G1"));
    }

    @Test
    void воротаНельзяОбойтиПрямымЗапуском() throws IOException {
        Campaign c = atGate(0, null);
        for (String id : UndinBoss.STAGES) {
            assertThrows(IllegalStateException.class, () -> c.beginGarrisonBattle(id));
        }
        int time = c.dayPoints();
        c.state().seals.remove(Seals.BONE);
        assertGateClosed(c, 0, -1);
        c.grantSeal(Seals.BONE);
        c.hero().siegeEngine = false;
        assertGateClosed(c, 0, -1);
        c.hero().siegeEngine = true;
        c.state().aboardShip = true;
        assertGateClosed(c, 0, -1);
        c.state().aboardShip = false;
        c.state().x--;
        c.state().y--;
        assertGateClosed(c, 1, 0);
        c.state().x++;
        c.state().y++;
        assertEquals(Campaign.Outcome.CASTLE, c.move(0, -1).outcome());
        c.beginCastleBattle();
        assertEquals("T1", c.pendingGarrison());
        assertEquals(time, c.dayPoints());
    }

    private static void assertGateClosed(Campaign c, int dx, int dy) {
        assertEquals(Campaign.Outcome.BLOCKED, c.move(dx, dy).outcome());
        assertThrows(IllegalStateException.class, c::beginCastleBattle);
        assertNull(c.pendingGarrison());
        assertTrue(c.mapAvailable());
    }

    @Test
    void победаУчитываетсяОдинРазДажеПослеЗапускаСледующегоБоя() throws IOException {
        Campaign c = atGate(0, null);
        long gold = c.hero().gold;
        long authority = c.hero().authority;
        int spells = c.hero().spells.count(Spell.FREEZE);
        Battle first = c.beginCastleBattle();
        assertFalse(c.mapAvailable());
        assertNull(c.nextCastleStage());
        assertThrows(IllegalStateException.class, c::beginCastleBattle);
        assertThrows(IllegalStateException.class, () -> c.finishBattle(first));
        assertTrue(first.cast(Spell.FREEZE, first.enemies().getFirst(), 0, 0));
        AutoPlayer.playOut(first, 40_000);
        assertEquals(Battle.State.WON, first.state());
        Army survivors = new Army();
        first.writeBack(survivors);
        c.finishBattle(first);
        assertEquals(gold + first.loot(), c.hero().gold);
        assertTrue(c.hero().authority > authority);
        long rewarded = c.hero().authority;
        assertThrows(IllegalStateException.class, () -> c.finishBattle(first));
        assertEquals("T2", c.nextCastleStage());
        for (int slot = 0; slot < Army.SIZE; slot++) {
            assertEquals(survivors.get(slot), c.hero().army.get(slot));
        }
        Battle second = c.beginCastleBattle();
        assertThrows(IllegalStateException.class, () -> c.finishBattle(first));
        assertEquals("T2", c.pendingGarrison());
        assertEquals(1, c.state().castleStage);
        assertEquals(rewarded, c.hero().authority);
        assertEquals(gold + first.loot(), c.hero().gold);
        assertEquals(spells - 1, c.hero().spells.count(Spell.FREEZE));
        second.retreat();
        c.finishBattle(second);
        assertTrue(c.state().defeat);
    }

    @Test
    void обменДоСтартаМеняетБоевыеОтрядыИРезерв() throws IOException {
        for (int stage : new int[]{1, 2}) {
            Campaign c = atGate(stage, null);
            Army.Stack front = c.hero().army.get(4);
            Army.Stack reserve = c.hero().army.get(5);
            long hp = c.hero().army.totalHp(c.catalog());
            assertTrue(c.swapSlots(4, 5));
            Battle b = c.beginCastleBattle();
            assertEquals(0, b.enemyTurns());
            assertFalse(c.awaitingReorder());
            assertFalse(c.swapSlots(4, 5));
            assertEquals(hp, c.hero().army.totalHp(c.catalog()));
            assertStack(reserve, b.heroes().get(4));
            assertStack(front, b.reserve().getFirst());
        }
    }

    private static void assertStack(Army.Stack expected, BattleStack actual) {
        assertEquals(expected.type(), actual.type.id());
        assertEquals(expected.count(), actual.count);
    }

    @Test
    void гибельУндинаБезУничтоженияСтражиНеЗавершаетБой() throws IOException {
        Campaign c = atGate(2, null);
        Battle b = c.beginCastleBattle();
        BattleStack boss = b.enemies().stream().filter(s -> s.type.id() == UndinBoss.UNDIN).findFirst().orElseThrow();
        boss.pool = 1;
        c.hero().spells.setCount(Spell.LIGHTNING, 1);
        assertTrue(b.cast(Spell.LIGHTNING, boss, 0, 0));
        assertFalse(boss.alive());
        assertTrue(b.enemies().stream().anyMatch(BattleStack::alive));
        assertFalse(b.over());
        assertThrows(IllegalStateException.class, () -> c.finishBattle(b));
        AutoPlayer.playOut(b, 40_000);
        c.finishBattle(b);
        assertTrue(c.state().victory);
        assertFinished(c);
    }

    @Test
    void командыКартыИГородаНеМеняютСостояниеВШтурме() throws IOException {
        Campaign c = atGate(0, null);
        c.market("A");
        c.state().marketStock[0] = 5;
        c.state().convoy[0] = 2;
        c.state().marketSteps = 41;
        c.state().townSpells.remove("B");
        c.state().townWorkers.remove("B");
        c.contractOffer();
        for (int stage = 0; stage < 3; stage++) {
            if (stage > 0) {
                assertTrue(c.awaitingReorder());
                assertBlockedCommands(c);
            }
            Battle b = c.beginCastleBattle();
            assertBlockedCommands(c);
            AutoPlayer.playOut(b, 40_000);
            assertEquals(Battle.State.WON, b.state());
            c.finishBattle(b);
        }
        assertFinished(c);
    }

    private static void assertBlockedCommands(Campaign c) {
        Gson gson = new Gson();
        var before = gson.toJsonTree(CampaignSave.toDto(c.state()));
        String active = c.pendingGarrison();
        String next = c.nextCastleStage();
        assertEquals(Campaign.Outcome.BLOCKED, c.move(0, 1).outcome());
        assertFalse(c.useWorker(Campaign.Worker.DIGGER, 0, 1));
        assertFalse(c.recruit("d30", 1));
        assertThrows(IllegalStateException.class, () -> c.beginGarrisonBattle("G1"));
        assertThrows(IllegalStateException.class, () -> c.beginGarrisonBattle("ambush"));
        assertTrue(c.townMenu("A").isEmpty());
        assertNull(c.contractOffer());
        assertFalse(c.acceptContract());
        assertFalse(c.toggleShip("A"));
        assertNull(c.castleInfo());
        assertNull(c.townSpell("B"));
        assertFalse(c.buyTownSpell("A"));
        assertFalse(c.buySiegeEngine());
        assertEquals(0, c.townWorkers("B").length);
        assertFalse(c.buyWorkers("A", 0, 1));
        assertTrue(c.market("B").isEmpty());
        assertFalse(c.buyGoods(0, 1));
        assertFalse(c.sellGoods(0, 1));
        c.leaveMarket("B");
        c.openGate("a");
        assertEquals(before, gson.toJsonTree(CampaignSave.toDto(c.state())));
        assertEquals(active, c.pendingGarrison());
        assertEquals(next, c.nextCastleStage());
    }

    @Test
    void посадкаНаКорабльНедоступнаПослеПервойСтражи() throws IOException {
        Campaign c = atGate(0, null);
        assertTrue(c.toggleShip("A"));
        c.state().x = c.state().shipX + 1;
        c.state().y = c.state().shipY;
        c.state().castleStage = 1;
        int time = c.dayPoints();
        assertEquals(Campaign.Outcome.BLOCKED, c.move(-1, 0).outcome());
        assertFalse(c.isAboardShip());
        assertTrue(c.hasShip());
        assertEquals(time, c.dayPoints());
    }

    @Test
    void сохранениеПередКаждымБоемСохраняетРасстановкуИНаграды(@TempDir Path dir) throws IOException {
        Path file = dir.resolve("autosave.json");
        Campaign c = atGate(0, file);
        c.hero().spells.setCount(Spell.FREEZE, 3);
        for (int stage = 0; stage < 3; stage++) {
            if (stage > 0) {
                assertTrue(c.swapSlots(4, 5));
            }
            var expected = CampaignSave.toDto(c.state());
            Battle battle = c.beginCastleBattle();
            byte[] saved = Files.readAllBytes(file);
            assertTrue(battle.cast(Spell.FREEZE, battle.enemies().getFirst(), 0, 0));
            assertThrows(IllegalStateException.class, c::beginCastleBattle);
            assertThrows(IllegalStateException.class, () -> c.beginGarrisonBattle("T3"));
            c.saveAutosave();
            assertArrayEquals(saved, Files.readAllBytes(file));
            Campaign loaded = Campaign.resume(CampaignSave.read(file), Content.load(), 42, file);
            assertEquals(stage == 0, loaded.mapAvailable());
            assertEquals(stage > 0, loaded.awaitingReorder());
            assertEquals(UndinBoss.stageId(stage), loaded.nextCastleStage());
            assertNull(loaded.pendingGarrison());
            assertEquals(expected.gold, loaded.hero().gold);
            assertEquals(expected.authority, loaded.hero().authority);
            assertArrayEquals(expected.spellCounts, CampaignSave.toDto(loaded.state()).spellCounts);
            for (int slot = 0; slot < Army.SIZE; slot++) {
                assertEquals(c.hero().army.get(slot), loaded.hero().army.get(slot));
            }
            assertArrayEquals(saved, Files.readAllBytes(file));
            AutoPlayer.playOut(battle, 40_000);
            assertEquals(Battle.State.WON, battle.state());
            c.finishBattle(battle);
            assertEquals(expected.gold + battle.loot(), c.hero().gold);
            assertArrayEquals(saved, Files.readAllBytes(file));
        }
        assertTrue(c.state().victory);
    }

    @Test
    void старыеСохраненияИФиналИмеютОднозначныйРежим(@TempDir Path dir) throws IOException {
        Path file = dir.resolve("autosave.json");
        Campaign original = atGate(0, file);
        original.state().x = 10;
        original.state().y = 61;
        original.saveAutosave();
        var json = JsonParser.parseString(Files.readString(file)).getAsJsonObject();
        json.remove("castleStage");
        Files.writeString(file, json.toString());
        Campaign map = Campaign.resume(CampaignSave.read(file), Content.load(), 42, file);
        assertTrue(map.mapAvailable());
        assertThrows(IllegalStateException.class, map::beginCastleBattle);
        for (int stage = 1; stage <= 3; stage++) {
            json.addProperty("castleStage", stage);
            if (stage < 3) {
                Files.writeString(file, json.toString());
                Campaign loaded = Campaign.resume(CampaignSave.read(file), Content.load(), 42, file);
                assertTrue(loaded.awaitingReorder());
                assertEquals(original.hero().gold, loaded.hero().gold);
                assertEquals(original.hero().authority, loaded.hero().authority);
                assertBlockedCommands(loaded);
                loaded.beginCastleBattle();
                assertEquals(UndinBoss.stageId(stage), loaded.pendingGarrison());
            }
            json.addProperty("victory", stage == 3);
            json.addProperty("defeat", stage < 3);
            Files.writeString(file, json.toString());
            assertFinished(Campaign.resume(CampaignSave.read(file), Content.load(), 42, file));
            json.addProperty("defeat", false);
        }
    }

    @Test
    void отступлениеИПроигрышНаКаждомЭтапе() throws IOException {
        for (int stage = 0; stage < 3; stage++) {
            for (boolean retreat : new boolean[]{false, true}) {
                Campaign c = atGate(stage, null);
                long gold = c.hero().gold;
                long authority = c.hero().authority;
                if (!retreat) {
                    for (int i = 0; i < Army.SIZE; i++) {
                        c.hero().army.set(i, null);
                    }
                }
                Battle b = c.beginCastleBattle();
                if (retreat) {
                    b.retreat();
                }
                assertEquals(Battle.State.LOST, b.state());
                c.finishBattle(b);
                assertTrue(c.state().defeat);
                assertEquals(stage, c.state().castleStage);
                assertEquals(gold, c.hero().gold);
                assertEquals(authority, c.hero().authority);
                assertFinished(c);
            }
        }
    }
}
