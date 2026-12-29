package core.campaign.malgrimia;

import com.google.gson.JsonParser;
import core.legacy.ImportedGame;
import core.model.AncientMap;
import core.model.Army;
import core.model.Hero;
import core.model.Spell;
import core.model.WorldMap;
import core.model.battle.AutoPlayer;
import core.model.battle.Battle;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.io.TempDir;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.List;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNotNull;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertTrue;

class CampaignFlowTest {

    private static Campaign trial() throws IOException {
        return Campaign.start(TestSupport.dima(), Content.load(), TestSupport.originalTroops(), 42, true, null);
    }

    @Test
    void частиДревнейКартыНеЗависятОтКартыЗемли(@TempDir Path dir) throws IOException {
        Campaign c = trial();
        assertEquals(2, c.state().ancientMapParts);
        c.move(0, -1);
        c.move(0, -1);
        c.move(0, -1);
        assertTrue(c.buyContinentMap());
        Path path = dir.resolve("autosave.json");
        CampaignSave.write(path, c.state());
        assertEquals(2, CampaignSave.read(path).ancientMapParts);

        var old = JsonParser.parseString(Files.readString(path)).getAsJsonObject();
        old.remove("ancientMapParts");
        Files.writeString(path, old.toString());
        assertEquals(-1, CampaignSave.read(path).ancientMapParts);
        old.addProperty("trial", false);
        Files.writeString(path, old.toString());
        assertEquals(5, CampaignSave.read(path).ancientMapParts);
    }

    private static void findCell(Campaign c, java.util.function.IntPredicate want, int[] out) {
        for (int y = 0; y < WorldMap.SIZE; y++) {
            for (int x = 0; x < WorldMap.SIZE; x++) {
                if (want.test(c.tileAt(x, y)) && c.objectAt(x, y) == null) {
                    out[0] = x;
                    out[1] = y;
                    return;
                }
            }
        }
        throw new AssertionError("Клетка не найдена");
    }

    private static int[] adjacentWith(Campaign c, java.util.function.IntPredicate target,
                                      java.util.function.IntPredicate heroCell) {
        int[][] dirs = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        for (int y = 2; y < WorldMap.SIZE - 2; y++) {
            for (int x = 2; x < WorldMap.SIZE - 2; x++) {
                if (!target.test(c.tileAt(x, y)) || c.objectAt(x, y) != null) {
                    continue;
                }
                for (int[] d : dirs) {
                    int hx = x - d[0], hy = y - d[1];
                    if (heroCell.test(c.tileAt(hx, hy)) && c.objectAt(hx, hy) == null) {
                        return new int[]{hx, hy, d[0], d[1]};
                    }
                }
            }
        }
        throw new AssertionError("Соседняя клетка не найдена");
    }

    @Test
    void fortressGateOnlyFromSouthAndStartsAssault() throws IOException {
        Campaign c = trial();
        assertEquals(Campaign.Outcome.MOVED, c.move(0, -1).outcome());
        assertEquals(60, c.y());
        assertEquals(Campaign.Outcome.MOVED, c.move(0, -1).outcome());
        assertEquals(59, c.y());
        Campaign.MoveResult res = c.move(0, -1);
        assertEquals(Campaign.Outcome.FORTRESS, res.outcome());
        assertEquals("G1", res.id());
        assertEquals(59, c.y(), "герой остаётся перед воротами");
    }

    @Test
    void workersTransformTerrainAndCannotBridgeDeepWater() throws IOException {
        Campaign c = trial();
        int[] where = adjacentWith(c, code -> code == WorldMap.WATER || (code >= 0x30 && code <= 0x3F),
                code -> code == WorldMap.GRASS);
        c.state().x = where[0];
        c.state().y = where[1];
        int carpenters = c.workerCount(Campaign.Worker.CARPENTER);
        assertTrue(c.useWorker(Campaign.Worker.CARPENTER, where[2], where[3]));
        assertEquals(WorldMap.BRIDGE, c.tileAt(where[0] + where[2], where[1] + where[3]));
        assertEquals(carpenters - 1, c.workerCount(Campaign.Worker.CARPENTER));

        int[] forest = adjacentWith(c, code -> code >= 0x40 && code <= 0x4F, code -> code == WorldMap.GRASS);
        c.state().x = forest[0];
        c.state().y = forest[1];
        int lumberjacks = c.workerCount(Campaign.Worker.LUMBERJACK);
        assertTrue(c.useWorker(Campaign.Worker.LUMBERJACK, forest[2], forest[3]));
        assertEquals(WorldMap.GRASS, c.tileAt(forest[0] + forest[2], forest[1] + forest[3]));
        assertEquals(lumberjacks - 1, c.workerCount(Campaign.Worker.LUMBERJACK));

        int[] mountain = adjacentWith(c, code -> code >= 0x50 && code <= 0x5F, code -> code == WorldMap.GRASS);
        c.state().x = mountain[0];
        c.state().y = mountain[1];
        int stonecutters = c.workerCount(Campaign.Worker.STONECUTTER);
        assertTrue(c.useWorker(Campaign.Worker.STONECUTTER, mountain[2], mountain[3]));
        assertEquals(WorldMap.GRASS, c.tileAt(mountain[0] + mountain[2], mountain[1] + mountain[3]));
        assertEquals(stonecutters - 1, c.workerCount(Campaign.Worker.STONECUTTER));

        Campaign d = trial();
        int diggers = d.workerCount(Campaign.Worker.DIGGER);
        d.state().dayPoints = 150;
        assertTrue(d.useWorker(Campaign.Worker.DIGGER, 0, -1));
        int dig = d.tileAt(10, 60);
        assertTrue(dig >= 0x30 && dig <= 0x3F, "канал относится к банку воды");
        assertEquals(diggers - 1, d.workerCount(Campaign.Worker.DIGGER));

        // омут под будущим мостом плотники не замостить
        Content.MapObject gateA = c.object("gate", "a");
        int[] deep = gateA.cells()[0];
        int[][] dirs = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        boolean tested = false;
        for (int[] dir : dirs) {
            int hx = deep[0] - dir[0], hy = deep[1] - dir[1];
            if (c.tileAt(hx, hy) == WorldMap.DEEP_WATER) {
                continue;
            }
            if (!Campaign.isWalkable(c.tileAt(hx, hy)) || c.objectAt(hx, hy) != null) {
                continue;
            }
            c.state().x = hx;
            c.state().y = hy;
            int before = c.workerCount(Campaign.Worker.CARPENTER);
            assertFalse(c.useWorker(Campaign.Worker.CARPENTER, dir[0], dir[1]));
            assertEquals(WorldMap.DEEP_WATER, c.tileAt(deep[0], deep[1]));
            assertEquals(before, c.workerCount(Campaign.Worker.CARPENTER));
            tested = true;
            break;
        }
        assertTrue(tested, "найдена клетка рядом с омутом");
    }

    @Test
    void timeCostsDesertPenaltyWeekEndAndDefeat() throws IOException {
        Campaign c = trial();
        long goldBefore = c.hero().gold;
        c.state().dayPoints = 1;
        int stockBefore = c.dwellingStock("d30");
        Campaign.MoveResult res = c.move(0, -1);
        assertEquals(Campaign.Outcome.MOVED, res.outcome());
        assertEquals(51, c.weeksLeft());
        assertEquals(200, c.dayPoints());
        // TESTSAVE: драконы, гиганты, кентавры, эльфы, друиды.
        long paid = 10_000 + 21_600 + 10_000 + 4_530 + 6_300;
        assertEquals(goldBefore + 48_500 - paid, c.hero().gold);
        assertEquals(paid, c.takeWeekReport().paid());
        assertNull(c.takeWeekReport());
        assertEquals(c.hero().magicPower, c.hero().mana);
        assertEquals(stockBefore, c.dwellingStock("d30"));

        Campaign d = trial();
        int[] where = adjacentWith(d, code -> code >= 0x20 && code <= 0x2F, code -> code == WorldMap.GRASS);
        d.state().x = where[0];
        d.state().y = where[1];
        d.state().dayPoints = 150;
        assertEquals(Campaign.Outcome.MOVED, d.move(where[2], where[3]).outcome());
        assertEquals(150 - 1 - Campaign.DESERT_PENALTY, d.dayPoints());

        Campaign e = trial();
        e.state().weeksLeft = 1;
        e.state().dayPoints = 1;
        assertEquals(Campaign.Outcome.GAME_OVER, e.move(0, -1).outcome());
        assertTrue(e.state().defeat);
        assertEquals(goldBefore, e.hero().gold);
        assertNull(e.takeWeekReport());
        assertTrue(e.over());
        assertEquals(Campaign.Outcome.GAME_OVER, e.move(0, 1).outcome());
    }

    @Test
    void пирамидаПоказываетОстатокАвторитетаНезависимоОтЦеныИЗапаса() throws IOException {
        Campaign c = trial();
        Hero h = c.hero();
        var naiad = c.catalog().get(30);
        h.authority = 10L * naiad.hp();
        h.tempAuthority = 2L * naiad.hp();
        h.army.set(0, new Army.Stack(30, 2));
        h.army.set(9, new Army.Stack(30, 3));
        h.gold = 2L * naiad.cost();
        c.state().dwellingStock.put("d30", 4);
        assertEquals(7, c.recruitCapacity(naiad));
        assertEquals(2, c.maxRecruit("d30"));
        h.gold *= 10;
        assertEquals(4, c.maxRecruit("d30"));
        assertTrue(c.recruit("d30", 4));
        assertEquals(3, c.recruitCapacity(naiad));
        assertEquals(0, c.maxRecruit("d30"));
        h.authority = 0;
        assertEquals(0, c.recruitCapacity(naiad));
    }

    @Test
    void заполненнаяАрмияПринимаетТолькоУжеИмеющийсяТип() throws IOException {
        Campaign c = trial();
        for (int i = 0; i < Army.SIZE; i++) {
            c.hero().army.set(i, new Army.Stack(i, 1));
        }
        assertEquals(0, c.maxRecruit("d30"));
        assertFalse(c.recruit("d30", 1));
        c.hero().army.set(9, new Army.Stack(30, 1));
        assertTrue(c.maxRecruit("d30") > 0);
        assertTrue(c.recruit("d30", 1));
        assertEquals(2, c.hero().army.get(9).count());
    }

    @Test
    void dwellingRecruitRespectsStockAuthorityAndGold() throws IOException {
        Campaign c = trial();
        Hero h = c.hero();
        int stock = c.dwellingStock("d30");
        assertEquals(30, stock);
        long goldBefore = h.gold;
        assertTrue(c.recruit("d30", 2));
        assertEquals(2, h.army.countOf(30));
        assertEquals(goldBefore - 2L * 4500, h.gold);
        assertEquals(stock - 2, c.dwellingStock("d30"));
        assertFalse(c.recruit("d30", stock), "нельзя купить больше запаса");
        assertFalse(c.recruit("d30", 0));
        long goldAfter = h.gold;
        h.gold = 0;
        assertFalse(c.recruit("d30", 1));
        h.gold = goldAfter;
        h.authority = 1000;
        assertFalse(c.recruit("d30", 1), "предел авторитета");
    }

    @Test
    void доходОсновногоПоходаПокрываетРасходДоРоспуска() throws IOException {
        ImportedGame g = TestSupport.dima();
        boolean[] all = {true, true, true, true, true};
        ImportedGame complete = new ImportedGame(g.hero(), new AncientMap(5, all, all), 3, g.hostState(),
                g.openedContinents(), g.legacyWeeks(), g.troopOfWeek(), g.murlants(), g.save());
        Campaign c = Campaign.start(complete, Content.load(), TestSupport.originalTroops(), 42, false, null);
        assertEquals(5, c.state().ancientMapParts);
        Hero hero = c.hero();
        for (int i = 0; i < Army.SIZE; i++) {
            hero.army.set(i, null);
        }
        hero.army.set(9, new Army.Stack(0, 32));
        hero.gold = 10;
        hero.weeklyIncome = 90;
        hero.tempAuthority = 75;
        hero.mana = 0;
        int stock = c.dwellingStock("d30");
        c.state().dwellingStock.put("d30", 0);
        c.state().dayPoints = 1;
        assertEquals(Campaign.Outcome.MOVED, c.move(0, -1).outcome());
        assertEquals(new Campaign.WeekReport(51, 90, 0, 80, 20, List.of()), c.takeWeekReport());
        assertEquals(20, hero.gold);
        assertEquals(32, hero.army.get(9).count());
        assertEquals(0, hero.tempAuthority);
        assertEquals(hero.magicPower, hero.mana);
        assertEquals(stock, c.dwellingStock("d30"));
        assertEquals(0, c.state().weekParity);
        assertEquals(200, c.dayPoints());
        assertEquals(51, c.weeksLeft());
    }

    @Test
    void старыйСейвИДвеНеделиСРоспуском(@TempDir Path dir) throws IOException {
        Campaign c = trial();
        Path file = dir.resolve("autosave.json");
        for (int i = 0; i < Army.SIZE; i++) {
            c.hero().army.set(i, null);
        }
        c.hero().army.set(0, new Army.Stack(23, 1));
        c.hero().army.set(5, new Army.Stack(25, 7));
        c.hero().army.set(9, new Army.Stack(0, 4));
        c.hero().gold = 0;
        c.hero().weeklyIncome = 0;
        c.state().murlants.set(0, c.state().murlants.getFirst().withLifeWeeks(2));
        c.state().dayPoints = 1;
        CampaignSave.write(file, c.state());
        var old = com.google.gson.JsonParser.parseString(Files.readString(file)).getAsJsonObject();
        for (String field : List.of("aboardShip", "weekParity", "marketSteps", "townWorkers")) {
            old.remove(field);
        }
        Files.writeString(file, old.toString());
        c = Campaign.resume(CampaignSave.read(file), Content.load(), 42, file);
        assertNull(c.takeWeekReport());
        assertEquals(0, c.hero().gold);
        assertEquals(2, c.catalog().get(25).lifeWeeks());
        assertEquals(Campaign.Outcome.MOVED, c.move(0, -1).outcome());
        assertEquals(90, c.hero().gold);
        assertNull(c.hero().army.get(0));
        assertEquals(1, c.catalog().get(25).lifeWeeks());
        assertEquals(c.catalog().get(25), c.state().murlants.getFirst());
        c.takeWeekReport();
        CampaignSave.write(file, c.state());
        Campaign resumed = Campaign.resume(CampaignSave.read(file), Content.load(), 42, file);
        assertNull(resumed.takeWeekReport());
        assertEquals(90, resumed.hero().gold);
        assertEquals(1, resumed.catalog().get(25).lifeWeeks());
        for (Campaign run : List.of(c, resumed)) {
            run.state().dayPoints = 1;
            assertEquals(Campaign.Outcome.MOVED, run.move(0, 1).outcome());
            assertEquals(80, run.hero().gold);
            assertNull(run.hero().army.get(5));
            assertEquals(new Army.Stack(0, 4), run.hero().army.get(9));
        }
        assertEquals(c.takeWeekReport(), resumed.takeWeekReport());
        assertEquals(c.state().murlants, resumed.state().murlants);
        assertEquals(c.catalog().get(25), resumed.catalog().get(25));
    }

    @Test
    void townAndDwellingDialogsDoNotMoveHero() throws IOException {
        Campaign c = trial();
        for (Content.MapObject obj : List.of(
                c.object("town", "A"), c.object("town", "B"), c.object("dwelling", "d30"))) {
            assertNotNull(obj);
            boolean tested = false;
            int[][] dirs = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
            for (int[] d : dirs) {
                int hx = obj.x() - d[0];
                int hy = obj.y() - d[1];
                if (!WorldMap.inside(hx, hy) || !Campaign.isWalkable(c.tileAt(hx, hy))
                        || c.objectAt(hx, hy) != null) {
                    continue;
                }
                c.state().x = hx;
                c.state().y = hy;
                c.state().dayPoints = 1;
                Campaign.MoveResult r = c.move(d[0], d[1]);
                assertNotNull(c.takeWeekReport());
                assertNull(c.takeWeekReport());
                assertEquals(200, c.dayPoints());
                if ("town".equals(obj.type())) {
                    assertEquals(Campaign.Outcome.TOWN, r.outcome());
                } else {
                    assertEquals(Campaign.Outcome.DWELLING, r.outcome());
                }
                assertEquals(obj.id(), r.id());
                assertEquals(hx, c.x(), "герой остаётся на месте после " + obj.id());
                assertEquals(hy, c.y(), "герой остаётся на месте после " + obj.id());
                tested = true;
                break;
            }
            assertTrue(tested, "найдена клетка рядом с " + obj.id());
        }
    }

    @Test
    void treasureGivesAuthorityAndResurrectionsOnce() throws IOException {
        Campaign c = trial();
        c.state().x = 16;
        c.state().y = 18;
        long authority = c.hero().authority;
        int res = c.hero().spells.count(Spell.RESURRECT);
        c.state().dayPoints = 1;
        Campaign.MoveResult r = c.move(0, 1);
        assertEquals(Campaign.Outcome.TREASURE, r.outcome());
        assertNotNull(c.takeWeekReport());
        assertNull(c.takeWeekReport());
        assertEquals(authority + 1000, c.hero().authority);
        assertEquals(res + 3, c.hero().spells.count(Spell.RESURRECT));
        assertEquals(WorldMap.GRASS, c.tileAt(16, 19));
        assertTrue(c.move(0, -1).moved());
        assertTrue(c.move(0, 1).moved(), "повторно клад не срабатывает");
        assertEquals(authority + 1000, c.hero().authority);
        assertEquals(res + 3, c.hero().spells.count(Spell.RESURRECT));
    }

    @Test
    void labyrinthTrapsWork() throws IOException {
        Campaign w = trial();
        w.state().x = 43;
        w.state().y = 21;
        w.state().dayPoints = 150;
        Campaign.MoveResult wr = w.move(0, 1);
        assertEquals(Campaign.Outcome.TRAP, wr.outcome());
        assertEquals("whirlpool", wr.id());
        assertEquals(46, w.x());
        assertEquals(26, w.y(), "возврат к вратам Тёмного замка");
        assertEquals(150 - 1 - Campaign.WHIRLPOOL_TIME, w.dayPoints());

        Campaign r = trial();
        r.state().x = 43;
        r.state().y = 15;
        int dragons = r.hero().army.countOf(23);
        r.state().dayPoints = 1;
        Campaign.MoveResult rr = r.move(0, 1);
        assertNotNull(r.takeWeekReport());
        assertNull(r.takeWeekReport());
        assertEquals(Campaign.Outcome.TRAP, rr.outcome());
        assertEquals("rockfall", rr.id());
        assertEquals(dragons - (int) Math.floor(dragons * 0.05), r.hero().army.countOf(23));
        assertEquals(19, r.hero().army.countOf(23));
    }

    @Test
    void ambushBattleClearsTrap() throws IOException {
        Campaign c = TestSupport.strongCampaign(Content.load(), 777, null, true);
        c.state().x = 52;
        c.state().y = 21;
        Campaign.MoveResult res = c.move(0, 1);
        assertEquals(Campaign.Outcome.TRAP, res.outcome());
        assertEquals("ambush", res.id());
        Battle b = c.beginGarrisonBattle("ambush");
        AutoPlayer.playOut(b, 20_000);
        assertEquals(Battle.State.WON, b.state());
        c.finishBattle(b);
        assertTrue(c.state().done.contains("trap:ambush"));
        assertTrue(c.mapAvailable());
        assertFalse(c.awaitingReorder());
        assertTrue(c.hero().authority > 60_000);
    }

    @Test
    void capturingFortressG1RewardsAndOpensBridgeA() throws IOException {
        Campaign c = TestSupport.strongCampaign(Content.load(), 1993, null, true);
        Campaign.MoveResult res = c.move(0, 1); // сдвиг с места не нужен: штурм по гарнизону
        assertNotNull(res);
        long gold = c.hero().gold;
        long authority = c.hero().authority;
        Battle b = c.beginGarrisonBattle("G1");
        AutoPlayer.playOut(b, 20_000);
        assertEquals(Battle.State.WON, b.state());
        long loot = b.loot();
        c.finishBattle(b);
        assertTrue(c.state().done.contains("fortress:G1"));
        assertTrue(c.mapAvailable());
        assertFalse(c.awaitingReorder());
        assertTrue(c.state().openGates.contains("a"));
        assertEquals(WorldMap.BRIDGE, c.tileAt(13, 49), "мост a открыт");
        assertEquals(WorldMap.BRIDGE, c.tileAt(43, 55));
        assertEquals(gold + loot, c.hero().gold);
        assertTrue(c.hero().authority > authority);
        // взятая крепость больше не штурмуется
        c.state().x = 10;
        c.state().y = 59;
        Campaign.MoveResult again = c.move(0, -1);
        assertEquals(Campaign.Outcome.BLOCKED, again.outcome());
    }

    @Test
    void sealsOpenDarkCastleAndThreeStagesWinTheGame() throws IOException {
        Campaign c = TestSupport.strongCampaign(Content.load(), 1993, null, true);
        c.state().x = 49;
        c.state().y = 14;
        Campaign.MoveResult locked = c.move(0, -1);
        assertEquals(Campaign.Outcome.BLOCKED, locked.outcome());
        assertTrue(locked.message().contains("Печат"));

        for (String fort : List.of("G2", "G3", "G4")) {
            Battle b = c.beginGarrisonBattle(fort);
            AutoPlayer.playOut(b, 20_000);
            assertEquals(Battle.State.WON, b.state(), "штурм " + fort);
            c.finishBattle(b);
        }
        assertEquals(3, c.state().seals.size());
        assertTrue(c.state().openGates.contains("G"));
        assertEquals(WorldMap.GRASS, c.tileAt(46, 25));

        c.state().x = 49;
        c.state().y = 14;
        Campaign.MoveResult enter = c.move(0, -1);
        assertEquals(Campaign.Outcome.CASTLE, enter.outcome());
        assertEquals("C", enter.id());

        for (int stage = 0; stage < UndinBoss.STAGE_COUNT; stage++) {
            if (stage > 0) {
                assertTrue(c.awaitingReorder());
                assertTrue(c.swapSlots(4, 5));
                assertTrue(c.swapSlots(4, 5));
            }
            Battle b = c.beginCastleBattle();
            assertNotNull(b);
            assertFalse(c.swapSlots(4, 5));
            AutoPlayer.playOut(b, 40_000);
            assertEquals(Battle.State.WON, b.state(), "этап " + stage);
            c.finishBattle(b);
        }
        assertEquals(3, c.state().castleStage);
        assertTrue(c.state().victory);
        assertFalse(c.state().defeat);
        assertTrue(c.over());
    }

    @Test
    void lostBattleEndsCampaign() throws IOException {
        Campaign c = trial();
        c.state().x = 10;
        c.state().y = 59;
        // подменяем армию на слабый стек, чтобы заведомо проиграть Г1
        for (int i = 0; i < Army.SIZE; i++) {
            c.hero().army.set(i, null);
        }
        c.hero().army.set(0, new Army.Stack(0, 1));
        Battle b = c.beginGarrisonBattle("G1");
        AutoPlayer.playOut(b, 5_000);
        assertEquals(Battle.State.LOST, b.state());
        c.finishBattle(b);
        assertTrue(c.state().defeat);
        assertTrue(c.hero().army.isEmpty());
        assertTrue(c.over());
    }

    @Test
    void autosaveWritesAndRestoresFullState(@TempDir Path dir) throws IOException {
        Path file = dir.resolve("saves/autosave.json");
        Content content = Content.load();
        ImportedGame g = TestSupport.dima();
        Campaign c = Campaign.start(g, content, TestSupport.originalTroops(), 123, true, file);
        c.move(0, -1);
        c.hero().gold = 1234567;
        c.hero().spells.setCount(Spell.RESURRECT, 7);
        c.state().done.add("treasure:T");
        c.state().openGates.add("a");
        c.saveAutosave();
        assertTrue(Files.exists(file));
        CampaignState loaded = CampaignSave.read(file);
        assertEquals(1234567, loaded.hero.gold);
        assertEquals(c.x(), loaded.x);
        assertEquals(c.y(), loaded.y);
        assertEquals(7, loaded.hero.spells.count(Spell.RESURRECT));
        assertEquals(20, loaded.hero.army.countOf(23));
        assertEquals(12, loaded.hero.workers.carpenters);
        assertEquals(32, loaded.hero.magicPower);
        assertTrue(loaded.trial);
        assertEquals(c.scale(), loaded.scale);
        assertTrue(loaded.done.contains("treasure:T"));
        assertTrue(loaded.openGates.contains("a"));
        assertEquals(c.tileAt(13, 49), loaded.tiles[49 * WorldMap.SIZE + 13] & 0xFF);

        Campaign resumed = Campaign.resume(loaded, content, 123, file);
        assertEquals(c.x(), resumed.x());
        assertEquals(c.y(), resumed.y());
        assertEquals(loaded.hero.authority, resumed.hero().authority);
        assertEquals(WorldMap.BRIDGE, resumed.tileAt(13, 49));
        assertNotNull(resumed.catalog().get(30));

        // автосохранение пишется автоматически перед боем
        Files.delete(file);
        Battle b = resumed.beginGarrisonBattle("G1");
        assertTrue(Files.exists(file));
        assertNotNull(b);
    }

    @Test
    void trapsVisibleWithMagicPower20() throws IOException {
        Campaign c = trial();
        assertTrue(c.trapsVisible());
        c.hero().magicPower = 19;
        assertFalse(c.trapsVisible());
    }
}
