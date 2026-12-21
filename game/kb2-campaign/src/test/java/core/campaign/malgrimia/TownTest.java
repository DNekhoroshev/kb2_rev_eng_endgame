package core.campaign.malgrimia;

import core.model.Hero;
import core.model.Spell;
import core.model.TroopType;
import core.model.WorldMap;
import core.model.battle.AutoPlayer;
import core.model.battle.Battle;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.io.TempDir;

import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.List;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNotEquals;
import static org.junit.jupiter.api.Assertions.assertNotNull;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

class TownTest {

    private static Campaign trial(long seed) throws IOException {
        return Campaign.start(TestSupport.dima(), Content.load(), TestSupport.originalTroops(), seed, true, null);
    }

    private static long garrisonValue(Campaign c, String id) {
        long v = 0;
        for (Battle.Enemy e : Garrisons.build(c.content(), id, c.scale(), c.catalog())) {
            v += (long) e.count() * e.type().cost();
        }
        return v;
    }

    @Test
    void menuHasSevenOriginalItemsAndNoReinforce() throws IOException {
        Campaign c = trial(42);
        List<String> menu = c.townMenu("A");
        assertEquals(7, menu.size());
        assertEquals("1) Заключить контракт", menu.get(0));
        assertEquals("2) Купить корабль($500).", menu.get(1));
        assertEquals("3) Спросить о замке", menu.get(2));
        assertTrue(menu.get(3).startsWith("4) Купить волшебство ("), menu.get(3));
        assertEquals("5) Купить стенобитное орудие ($3000)", menu.get(4));
        assertEquals("6) Работники", menu.get(5));
        assertEquals("7) Товар", menu.get(6));
        for (String line : menu) {
            assertFalse(line.contains("Пополнить"), "пункта «Пополнить ряды» быть не должно: " + line);
        }
    }

    @Test
    void contractOffersCycleSkippingCapturedCastles() throws IOException {
        Campaign c = trial(42);
        Campaign.ContractOffer g1 = c.contractOffer();
        assertEquals("G1", g1.id());
        assertEquals("Причальный острог", g1.title());
        assertEquals(garrisonValue(c, "G1") / 100, g1.estimate());
        assertTrue(g1.estimate() > 0);

        assertTrue(c.acceptContract());
        assertEquals("G1", c.state().contractId);

        Campaign.ContractOffer g2 = c.contractOffer();
        assertEquals("G2", g2.id());
        assertEquals("Костяной брод", g2.title());
        assertEquals("G3", c.contractOffer().id());
        assertEquals("G4", c.contractOffer().id());
        assertEquals("G1", c.contractOffer().id(), "очередь замыкается по кругу");

        c.state().done.add("fortress:G2");
        assertEquals("G3", c.contractOffer().id(), "взятая крепость пропускается");

        for (String id : List.of("G1", "G3", "G4")) {
            c.state().done.add("fortress:" + id);
        }
        assertNull(c.contractOffer());
        assertFalse(c.acceptContract(), "принять нечего");
    }

    @Test
    void contractRewardIsTenthOfLootOnlyForTheTarget() throws IOException {
        Campaign c = TestSupport.strongCampaign(Content.load(), 1993, null, true);
        Campaign.ContractOffer offer = c.contractOffer();
        assertEquals("G1", offer.id());
        assertTrue(c.acceptContract());
        Battle b = c.beginGarrisonBattle("G1");
        AutoPlayer.playOut(b, 20_000);
        assertEquals(Battle.State.WON, b.state());
        long loot = b.loot();
        long goldBefore = c.hero().gold;
        c.finishBattle(b);
        assertEquals(goldBefore + loot + loot / 10, c.hero().gold, "добыча + 10 % по контракту");
        assertNull(c.state().contractId, "контракт выполнен");
        assertTrue(c.lastMessage().contains("Контракт выполнен"), c.lastMessage());

        Campaign d = TestSupport.strongCampaign(Content.load(), 1993, null, true);
        assertNotNull(d.contractOffer());
        assertTrue(d.acceptContract());
        Battle other = d.beginGarrisonBattle("G2");
        AutoPlayer.playOut(other, 40_000);
        assertEquals(Battle.State.WON, other.state());
        long dLoot = other.loot();
        long dGold = d.hero().gold;
        d.finishBattle(other);
        assertEquals(dGold + dLoot, d.hero().gold, "захват не того замка бонуса не даёт");
        assertEquals("G1", d.state().contractId, "контракт остаётся в силе");
    }

    @Test
    void shipPurchasePlacesTileNearTownAndCancelRestoresIt() throws IOException {
        Campaign c = trial(42);
        Hero h = c.hero();
        h.gold = 20_000;
        assertFalse(c.hasShip());
        assertEquals(WorldMap.WATER, c.tileAt(2, 54));

        assertTrue(c.toggleShip("A"));
        assertEquals(20_000 - 500, h.gold);
        assertTrue(c.hasShip());
        assertEquals(WorldMap.SHIP, c.tileAt(2, 54), "корабль на первой воде в скане 3×3 (dx снаружи, dy внутри)");
        assertEquals(2, c.state().shipX);
        assertEquals(54, c.state().shipY);
        assertEquals(WorldMap.WATER, c.state().shipUnder);
        assertEquals(WorldMap.SHIP, c.state().tiles[54 * WorldMap.SIZE + 2] & 0xFF);

        assertTrue(c.townMenu("A").get(1).contains("Отменить корабль"));
        assertTrue(c.townMenu("B").get(1).contains("Отменить корабль"), "пункт общий для всех городов");

        long goldAfterBuy = h.gold;
        assertTrue(c.toggleShip("B"), "отменить корабль можно из любого города");
        assertEquals(WorldMap.WATER, c.tileAt(2, 54));
        assertFalse(c.hasShip());
        assertEquals(goldAfterBuy, h.gold, "отмена корабля деньги не возвращает");
        assertEquals(-1, c.state().shipX);
        assertTrue(c.townMenu("A").get(1).contains("Купить корабль"));

        h.gold = 499;
        assertFalse(c.toggleShip("A"), "без денег корабль не купить");
        assertFalse(c.hasShip());
        assertEquals(499, h.gold);

        h.gold = 1000;
        assertTrue(c.toggleShip("B"));
        assertEquals(WorldMap.SHIP, c.tileAt(35, 33));
        assertEquals(35, c.state().shipX);

        // без воды и моста рядом с городом корабль не ставится и деньги не списываются
        Campaign dry = trial(42);
        dry.hero().gold = 1000;
        Content.MapObject townA = dry.object("town", "A");
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (dx != 0 || dy != 0) {
                    dry.map().set(townA.x() + dx, townA.y() + dy, WorldMap.GRASS);
                }
            }
        }
        assertFalse(dry.toggleShip("A"));
        assertFalse(dry.hasShip());
        assertEquals(1000, dry.hero().gold);
        assertTrue(dry.lastMessage().contains("нет воды"), dry.lastMessage());

        // мост тоже годится для стоянки, если воды рядом нет
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (dx != 0 || dy != 0) {
                    dry.map().set(townA.x() + dx, townA.y() + dy, WorldMap.GRASS);
                }
            }
        }
        dry.map().set(townA.x() + 1, townA.y(), WorldMap.BRIDGE);
        assertTrue(dry.toggleShip("A"));
        assertEquals(WorldMap.SHIP, dry.tileAt(townA.x() + 1, townA.y()));
        assertEquals(WorldMap.BRIDGE, dry.state().shipUnder);
        assertTrue(dry.toggleShip("A"));
        assertEquals(WorldMap.BRIDGE, dry.tileAt(townA.x() + 1, townA.y()), "отмена возвращает мост");
    }

    @Test
    void castleInfoShowsNameAndQualitativeStacks() throws IOException {
        assertEquals("Несколько", Campaign.qualitative(29));
        assertEquals("Немного", Campaign.qualitative(30));
        assertEquals("Немного", Campaign.qualitative(99));
        assertEquals("Много", Campaign.qualitative(100));
        assertEquals("Много", Campaign.qualitative(249));
        assertEquals("Толпа", Campaign.qualitative(250));
        assertEquals("Толпа", Campaign.qualitative(499));
        assertEquals("Армия", Campaign.qualitative(500));

        Campaign c = trial(42);
        Campaign.CastleInfo info = c.castleInfo();
        assertNotNull(info);
        String id = null;
        for (String candidate : List.of("G1", "G2", "G3", "G4")) {
            if (Garrisons.title(c.content(), candidate).equals(info.title())) {
                id = candidate;
            }
        }
        assertNotNull(id, "название замка из garrisons.json: " + info.title());
        List<Battle.Enemy> enemies = Garrisons.build(c.content(), id, c.scale(), c.catalog());
        assertEquals(enemies.size(), info.stacks().size());
        for (int i = 0; i < enemies.size(); i++) {
            assertEquals(enemies.get(i).type().name(), info.stacks().get(i).troop());
            assertEquals(Campaign.qualitative(enemies.get(i).count()), info.stacks().get(i).qualitative());
        }

        for (String candidate : List.of("G1", "G2", "G3", "G4")) {
            c.state().done.add("fortress:" + candidate);
        }
        assertNull(c.castleInfo());
    }

    @Test
    void townSpellIsAssignedAtStartAndBoughtWithinCapacity() throws IOException {
        Campaign c = trial(42);
        assertTrue(c.state().townSpells.containsKey("A") && c.state().townSpells.containsKey("B"));
        Campaign.TownSpell a = c.townSpell("A");
        assertEquals(Campaign.SPELL_PRICES[a.spell().ordinal()], a.price());
        assertTrue(c.townMenu("A").get(3).contains(a.spell().title), "в меню название заклинания");
        assertTrue(c.townMenu("A").get(3).contains("$" + a.price()), "в меню цена заклинания");

        Hero h = c.hero();
        for (Spell sp : Spell.values()) {
            h.spells.setCount(sp, 0);
        }
        h.spells.setCapacity(5);
        h.gold = 100_000;
        assertTrue(c.buyTownSpell("A"));
        assertEquals(100_000 - a.price(), h.gold);
        assertEquals(1, h.spells.count(a.spell()));
        assertTrue(c.lastMessage().contains("4 волшебств"), c.lastMessage());

        h.gold = 0;
        assertFalse(c.buyTownSpell("A"), "без золота не купить");
        assertEquals(1, h.spells.count(a.spell()));

        h.gold = 100_000;
        h.spells.setCount(a.spell(), 5);
        assertFalse(c.buyTownSpell("A"), "книга заполнена");
        assertTrue(c.lastMessage().contains("0 волшебств"), c.lastMessage());
        assertEquals(100_000, h.gold);
    }

    @Test
    void siegeEngineCosts3000AndGatesAssault() throws IOException {
        Campaign c = trial(42);
        Hero h = c.hero();
        h.siegeEngine = false;
        h.gold = 5000;
        c.state().x = 10;
        c.state().y = 59;
        Campaign.MoveResult visit = c.move(0, -1);
        assertEquals(Campaign.Outcome.FORTRESS, visit.outcome());
        assertTrue(c.canVisitLandOwner());
        assertTrue(visit.message().contains("стенобитное орудие"), visit.message());
        assertThrows(IllegalStateException.class, () -> c.beginGarrisonBattle("G1"));

        assertTrue(c.buySiegeEngine());
        assertEquals(2000, h.gold);
        assertTrue(h.siegeEngine);
        assertFalse(c.buySiegeEngine(), "повторно не покупается");
        assertEquals(2000, h.gold);

        Campaign.MoveResult assault = c.move(0, -1);
        assertEquals(Campaign.Outcome.FORTRESS, assault.outcome());
        assertEquals("G1", assault.id());
        assertTrue(assault.message().contains("Причальный острог"), "название крепости из garrisons.json");

        Campaign d = trial(42);
        d.hero().siegeEngine = false;
        d.hero().gold = 2999;
        assertFalse(d.buySiegeEngine());
        assertEquals(2999, d.hero().gold);
        assertFalse(d.hero().siegeEngine);
    }

    @Test
    void townWorkersBuyFromStockWithPoorDiscountAndWeeklyRefill() throws IOException {
        Campaign c = trial(42);
        Hero h = c.hero();
        h.gold = 20_000;
        assertEquals(List.of(2, 2, 2, 1), List.of(c.townWorkers("A")[0], c.townWorkers("A")[1],
                c.townWorkers("A")[2], c.townWorkers("A")[3]));

        int carpenters = h.workers.carpenters;
        assertTrue(c.buyWorkers("A", 0, 2));
        assertEquals(20_000 - 2 * 500, h.gold);
        assertEquals(carpenters + 2, h.workers.carpenters);
        assertEquals(0, c.townWorkers("A")[0]);
        assertFalse(c.buyWorkers("A", 0, 1), "запас города исчерпан");

        int diggers = h.workers.diggers;
        assertTrue(c.buyWorkers("A", 2, 1), "землекопы — 800");
        assertEquals(20_000 - 1000 - 800, h.gold);
        assertEquals(diggers + 1, h.workers.diggers);
        assertEquals(1, c.townWorkers("A")[2]);

        assertFalse(c.buyWorkers("A", 3, 2), "камнетесов в городе всего 1");
        assertFalse(c.buyWorkers("A", 0, 0));
        assertFalse(c.buyWorkers("A", 4, 1));

        // «скидка бедным»: при золоте <= 5000 цена = Random(цена), при 5001 — полная
        h.gold = 5000;
        assertTrue(c.buyWorkers("B", 1, 1), "лесорубы в B стоят 500");
        long paid = 5000 - h.gold;
        assertTrue(paid >= 0 && paid < 500, "случайная цена меньше 500: " + paid);
        assertTrue(c.lastMessage().contains("Лесорубы"));

        h.gold = 5001;
        assertTrue(c.buyWorkers("B", 0, 1));
        assertEquals(5001 - 500, h.gold, "при золоте 5001 скидки уже нет");

        // недельное пополнение: каждый второй конец недели один случайный город получает стартовый запас
        Campaign w = trial(7);
        for (String town : List.of("A", "B")) {
            int[] stock = w.townWorkers(town);
            for (int i = 0; i < stock.length; i++) {
                stock[i] = 0;
            }
        }
        w.state().dayPoints = 1;
        assertEquals(Campaign.Outcome.MOVED, w.move(0, -1).outcome());
        assertTrue(isZero(w.townWorkers("A")) && isZero(w.townWorkers("B")), "на первой неделе пополнения нет");
        w.state().dayPoints = 1;
        assertEquals(Campaign.Outcome.MOVED, w.move(0, -1).outcome());
        boolean refilledA = List.of(w.townWorkers("A")[0], w.townWorkers("A")[1], w.townWorkers("A")[2],
                w.townWorkers("A")[3]).equals(List.of(2, 2, 2, 1));
        boolean refilledB = List.of(w.townWorkers("B")[0], w.townWorkers("B")[1], w.townWorkers("B")[2],
                w.townWorkers("B")[3]).equals(List.of(1, 3, 1, 2));
        assertTrue(refilledA ^ refilledB, "ровно один случайный город пополнен");
    }

    private static boolean isZero(int[] a) {
        for (int v : a) {
            if (v != 0) {
                return false;
            }
        }
        return true;
    }

    @Test
    void marketGeneratesRefreshesBuysAndSells() throws IOException {
        Campaign c = trial(42);
        Hero h = c.hero();
        h.gold = 100_000;
        List<Campaign.MarketRow> rows = c.market("A");
        assertEquals(Campaign.GOODS, rows.size());
        int[] spreadA = {20, 30, 40, 50, 60, 70, 80};
        for (int g = 0; g < Campaign.GOODS; g++) {
            Campaign.MarketRow r = rows.get(g);
            assertEquals(Campaign.GOODS_NAMES[g], r.name());
            assertTrue(r.stock() == 0 || (r.stock() >= 20 && r.stock() <= 99), "запас: " + r.stock());
            int base = Campaign.GOODS_BASE[g];
            int s = spreadA[g];
            assertTrue(r.sell() >= base - s && r.sell() <= base, "sell в пределах разброса: " + r.sell());
            assertTrue(r.buy() >= r.sell() && r.buy() <= r.sell() + s, "buy >= sell в пределах разброса");
        }

        Campaign same = trial(42);
        assertEquals(rows, same.market("A"), "одинаковый seed — те же цены");

        int g = 0;
        while (rows.get(g).stock() == 0) {
            g++;
        }
        int stock = rows.get(g).stock();
        int buy = rows.get(g).buy();
        assertTrue(c.buyGoods(g, 1));
        assertEquals(100_000 - buy, h.gold);
        assertEquals(stock - 1, c.state().marketStock[g]);
        assertEquals(1, c.state().convoy[g]);
        assertEquals(buy, c.state().maxBuy[g]);
        assertTrue(c.lastMessage().contains(Campaign.GOODS_NAMES[g]));
        assertFalse(c.buyGoods(g, stock), "больше запаса купить нельзя");

        int sell = rows.get(g).sell();
        long goldBeforeSell = h.gold;
        assertTrue(c.sellGoods(g, 1));
        assertEquals(goldBeforeSell + sell, h.gold);
        assertEquals(stock, c.state().marketStock[g]);
        assertEquals(0, c.state().convoy[g]);
        assertEquals(0, c.state().maxBuy[g], "обоз пуст — maxBuy сбрасывается");
        assertFalse(c.sellGoods(g, 1), "продавать нечего");

        // другой город — другие цены
        List<Campaign.MarketRow> rowsB = c.market("B");
        assertEquals("B", c.state().marketTown);
        assertNotEquals(rows, rowsB);

        // после выхода шаги копятся; до 40 — цены те же, больше 40 — обновляются
        c.leaveMarket("B");
        assertEquals(rowsB, c.market("B"), "цены не меняются, пока не прошло 40 шагов");
        c.state().marketSteps = 41;
        List<Campaign.MarketRow> refreshed = c.market("B");
        assertNotEquals(rowsB, refreshed, "через 40 шагов цены обновляются");
        c.leaveMarket("B");
        assertEquals(refreshed, c.market("B"), "после выхода счётчик шагов сброшен");

        // «скидка бедным» при покупке товара
        Campaign poor = trial(42);
        poor.hero().gold = 4000;
        List<Campaign.MarketRow> poorRows = poor.market("A");
        int pg = 0;
        while (poorRows.get(pg).stock() == 0) {
            pg++;
        }
        int price = poorRows.get(pg).buy();
        assertTrue(poor.buyGoods(pg, 1));
        long paid = 4000 - poor.hero().gold;
        assertTrue(paid >= 0 && paid < price, "случайная цена меньше обычной: " + paid);
    }

    @Test
    void townStateSurvivesAutosaveAndOldSaveLoads(@TempDir Path dir) throws IOException {
        Path file = dir.resolve("autosave.json");
        Content content = Content.load();
        Campaign c = Campaign.start(TestSupport.dima(), content, TestSupport.originalTroops(), 123, true, file);
        c.hero().gold = 50_000;
        assertTrue(c.toggleShip("A"));
        assertEquals("G1", c.contractOffer().id());
        assertTrue(c.acceptContract());
        assertTrue(c.buyWorkers("A", 0, 1));
        List<Campaign.MarketRow> rows = c.market("A");
        int g = 0;
        while (rows.get(g).stock() == 0) {
            g++;
        }
        assertTrue(c.buyGoods(g, 2));
        c.leaveMarket("A");
        c.state().marketSteps = 3;
        int[] convoy = c.state().convoy.clone();
        int[] buy = c.state().marketBuy.clone();
        int[] sell = c.state().marketSell.clone();
        int[] stock = c.state().marketStock.clone();
        int[] workersA = c.townWorkers("A").clone();
        Integer spellA = c.state().townSpells.get("A");
        int spellB = c.townSpell("B").spell().ordinal();
        c.saveAutosave();

        CampaignState loaded = CampaignSave.read(file);
        Campaign resumed = Campaign.resume(loaded, content, 123, file);
        assertTrue(resumed.hasShip());
        assertEquals(2, resumed.state().shipX);
        assertEquals(54, resumed.state().shipY);
        assertEquals(WorldMap.SHIP, resumed.tileAt(2, 54));
        assertEquals("G1", resumed.state().contractId);
        assertEquals(0, resumed.state().contractCursor);
        assertArrayEquals(convoy, resumed.state().convoy);
        assertEquals("A", resumed.state().marketTown);
        assertEquals(3, resumed.state().marketSteps);
        assertArrayEquals(buy, resumed.state().marketBuy);
        assertArrayEquals(sell, resumed.state().marketSell);
        assertArrayEquals(stock, resumed.state().marketStock);
        assertArrayEquals(workersA, resumed.townWorkers("A"));
        assertEquals(spellA, resumed.state().townSpells.get("A"));
        assertEquals(spellB, resumed.townSpell("B").spell().ordinal());

        // старый автосейв без полей города читается и получает значения по умолчанию
        Path old = dir.resolve("old.json");
        Files.writeString(old, "{\"gold\": 100, \"spellCapacity\": 10, \"landingCounts\": {\"23\": 20}}",
                StandardCharsets.UTF_8);
        CampaignState oldState = CampaignSave.read(old);
        assertEquals(100, oldState.hero.gold);
        Campaign oldCampaign = Campaign.resume(oldState, content, 123, null);
        assertFalse(oldCampaign.hasShip());
        assertEquals(-1, oldCampaign.state().contractCursor);
        assertEquals(Campaign.GOODS, oldCampaign.state().convoy.length);
        assertNotNull(oldCampaign.townSpell("A"));
        assertEquals(4, oldCampaign.townWorkers("A").length);
        assertEquals(7, oldCampaign.townMenu("A").size());
        assertEquals(100, oldCampaign.hero().gold, "старое поле landingCounts проигнорировано");
    }
}
