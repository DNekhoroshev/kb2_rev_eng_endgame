package core.campaign.malgrimia;

import com.google.gson.JsonParser;
import core.model.Army;
import core.model.WorldMap;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.io.TempDir;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;

import static core.campaign.malgrimia.Campaign.Outcome.*;
import static org.junit.jupiter.api.Assertions.*;

class ShipMovementTest {
    private static Campaign trial() throws IOException {
        return Campaign.start(TestSupport.dima(), Content.load(), TestSupport.originalTroops(), 42, true, null);
    }

    private static Campaign aboard() throws IOException {
        Campaign c = trial();
        c.state().x = 3;
        c.state().y = 54;
        assertTrue(c.toggleShip("A"));
        assertEquals(MOVED, c.move(-1, 0).outcome());
        assertTrue(c.isAboardShip());
        return c;
    }

    private static void steps(Campaign c, int dx, int dy, int count) {
        for (int i = 0; i < count; i++) {
            Campaign.MoveResult result = c.move(dx, dy);
            assertEquals(MOVED, result.outcome(), result.message());
        }
    }

    private static void checkShip(Campaign c, int x, int y, boolean aboard) {
        assertTrue(c.hasShip());
        assertEquals(aboard, c.isAboardShip());
        assertEquals(x, c.state().shipX);
        assertEquals(y, c.state().shipY);
        if (aboard) {
            assertEquals(x, c.x());
            assertEquals(y, c.y());
        } else {
            assertEquals(WorldMap.SHIP, c.tileAt(x, y));
        }
        int ships = 0;
        for (int i = 0; i < c.state().tiles.length; i++) {
            int code = c.tileAt(i % WorldMap.SIZE, i / WorldMap.SIZE);
            assertEquals(code, c.state().tiles[i] & 0xFF);
            if (code == WorldMap.SHIP) {
                ships++;
            }
        }
        assertEquals(aboard ? 0 : 1, ships);
    }

    @Test
    void fromLandingToTownAndBackToTheCoast() throws IOException {
        Campaign c = trial();
        steps(c, -1, 0, 4);
        steps(c, 0, -1, 2);
        steps(c, -1, 0, 2);
        steps(c, 0, -1, 5);
        steps(c, -1, 0, 1);
        assertEquals(BLOCKED, c.move(-1, 0).outcome(), "пешком на воду нельзя");
        assertEquals(TOWN, c.move(0, 1).outcome());
        assertTrue(c.toggleShip("A"));
        long gold = c.hero().gold;
        int time = c.dayPoints();
        int market = c.state().marketSteps;
        steps(c, -1, 0, 1);
        assertEquals(WorldMap.WATER, c.tileAt(2, 54));
        assertEquals(c.tileAt(0, 52), c.overviewTile(0, 52, false));
        assertEquals(Campaign.UNKNOWN_TILE, c.overviewTile(0, 50, false));
        steps(c, 0, -1, 2);
        assertEquals(c.tileAt(0, 50), c.overviewTile(0, 50, false));
        checkShip(c, 2, 52, true);
        byte[] tiles = c.state().tiles.clone();
        for (int i = 0; i < 3; i++) {
            Campaign.MoveResult result = c.move(0, -1);
            assertEquals(BLOCKED, result.outcome());
            assertEquals("Нельзя терять берег из виду!", result.message());
        }
        checkShip(c, 2, 52, true);
        assertArrayEquals(tiles, c.state().tiles);
        assertEquals(Campaign.UNKNOWN_TILE, c.overviewTile(0, 49, false));
        assertEquals(time - 3, c.dayPoints());
        assertEquals(market + 3, c.state().marketSteps);
        steps(c, 0, 1, 4);
        steps(c, 1, 0, 1);
        checkShip(c, 2, 56, false);
        assertEquals(time - 8, c.dayPoints());
        steps(c, -1, 0, 1);
        steps(c, 1, 0, 1);
        assertTrue(c.toggleShip("B"));
        assertFalse(c.hasShip());
        assertEquals(WorldMap.WATER, c.tileAt(2, 56));
        assertEquals(gold, c.hero().gold);
    }

    @Test
    void cameraStopsAtMapEdgesAndShipCanTurnAround() throws IOException {
        assertEquals(new MapViewport(0, 0), MapViewport.at(0, 0));
        assertEquals(new MapViewport(61, 61), MapViewport.at(65, 65));
        Campaign c = aboard();
        steps(c, -1, 0, 2); // берег в x=3 виден благодаря ограничению камеры
        assertEquals(BLOCKED, c.move(-1, 0).outcome());
        checkShip(c, 0, 54, true);
        steps(c, 0, 1, 1);
        steps(c, 1, 0, 2);
        checkShip(c, 2, 55, true);
    }

    @Test
    void onlyLandInTheFarCornerCounts() throws IOException {
        Campaign c = aboard();
        steps(c, 0, -1, 2);
        // Будущее окно (0..4, 49..53) целиком в море.
        c.map().set(0, 49, WorldMap.BRIDGE);
        c.map().set(1, 49, WorldMap.DEEP_WATER);
        assertEquals(BLOCKED, c.move(0, -1).outcome());
        c.map().set(0, 49, WorldMap.BLACK_ROCK);
        c.map().set(2, 51, 0x30);
        steps(c, 0, -1, 1);
        assertEquals(0x30, c.tileAt(2, 51));
        steps(c, 0, 1, 1);
        c.map().set(0, 49, WorldMap.GRASS);
        steps(c, 0, -1, 1);
    }

    @Test
    void townDoesNotDisembarkAndWorkersAndCancellationAreDisabled() throws IOException {
        Campaign c = aboard();
        steps(c, 0, 1, 1);
        assertEquals(TOWN, c.move(1, 0).outcome());
        int time = c.dayPoints();
        int workers = c.workerCount(Campaign.Worker.CARPENTER);
        assertFalse(c.toggleShip("A"));
        assertFalse(c.useWorker(Campaign.Worker.CARPENTER, -1, 0));
        assertEquals(workers, c.workerCount(Campaign.Worker.CARPENTER));
        assertEquals(time, c.dayPoints());
        checkShip(c, 2, 55, true);
    }

    @Test
    void landingRespectsTerrainAndDesertCost() throws IOException {
        Campaign c = aboard();
        int time = c.dayPoints();
        for (int code : new int[]{WorldMap.DEEP_WATER, WorldMap.FOREST, WorldMap.MOUNTAIN,
                WorldMap.BLACK_ROCK, WorldMap.LOCKED_GATE, WorldMap.CASTLE_GATE}) {
            c.map().set(3, 54, code);
            assertEquals(BLOCKED, c.move(1, 0).outcome());
            assertTrue(c.isAboardShip());
        }
        c.map().set(3, 54, WorldMap.DESERT);
        steps(c, 1, 0, 1);
        assertEquals(time - 1 - Campaign.DESERT_PENALTY, c.dayPoints());
        assertFalse(c.isAboardShip());
        steps(c, -1, 0, 1);
        c.map().set(3, 54, WorldMap.BRIDGE);
        steps(c, 1, 0, 1);
        assertFalse(c.isAboardShip());
    }

    @Test
    void landingOnTreasureCollectsRewardAndLeavesShipBehind() throws IOException {
        Campaign c = aboard();
        Content.MapObject chest = c.object("treasure", "T");
        c.state().x = c.state().shipX = chest.x() - 1;
        c.state().y = c.state().shipY = chest.y();
        c.map().set(c.x(), c.y(), 0x35);
        long authority = c.hero().authority;
        assertEquals(TREASURE, c.move(1, 0).outcome());
        assertEquals(authority + chest.authority(), c.hero().authority);
        assertEquals(0x35, c.state().shipUnder);
        checkShip(c, chest.x() - 1, chest.y(), false);
        steps(c, -1, 0, 1);
        assertEquals(0x35, c.tileAt(c.x(), c.y()));
    }

    @Test
    void whirlpoolMovesHeroButNotTheShipAfterLanding() throws IOException {
        Campaign c = aboard();
        Content.MapObject trap = c.object("trap", "whirlpool");
        Content.MapObject gate = c.object("gate", Seals.GATE);
        c.state().x = c.state().shipX = trap.x() - 1;
        c.state().y = c.state().shipY = trap.y();
        c.map().set(c.x(), c.y(), WorldMap.WATER);
        assertEquals(TRAP, c.move(1, 0).outcome());
        assertEquals(gate.x(), c.x());
        assertEquals(gate.y() + 1, c.y());
        checkShip(c, trap.x() - 1, trap.y(), false);
    }

    @Test
    void shipCannotStartAssaultFromWater() throws IOException {
        Campaign c = aboard();
        Content.MapObject fortress = c.object("fortress", "G1");
        c.state().x = c.state().shipX = fortress.x();
        c.state().y = c.state().shipY = fortress.y() + 1;
        c.map().set(c.x(), c.y(), WorldMap.WATER);
        Campaign.MoveResult result = c.move(0, -1);
        assertEquals(BLOCKED, result.outcome());
        assertEquals("Сначала высадитесь на берег", result.message());
        assertTrue(c.isAboardShip());
    }

    @Test
    void weekAndCampaignCanEndAtSea() throws IOException {
        Campaign c = aboard();
        long gold = c.hero().gold;
        c.hero().army.set(9, new Army.Stack(25, 5));
        var type = c.catalog().get(25).withLifeWeeks(2);
        c.state().murlants.set(0, type);
        c.catalog().put(type);
        int weeks = c.weeksLeft();
        c.state().dayPoints = 1;
        steps(c, 0, -1, 1);
        assertEquals(weeks - 1, c.weeksLeft());
        checkShip(c, 2, 53, true);
        assertEquals(gold + 48_500 - 52_430, c.hero().gold);
        assertEquals(52_430, c.takeWeekReport().paid());
        assertEquals(1, c.catalog().get(25).lifeWeeks());
        assertEquals(Campaign.WEEK_DAYS, c.dayPoints());
        c.state().dayPoints = 1;
        c.state().weeksLeft = 1;
        assertEquals(GAME_OVER, c.move(0, 1).outcome());
        assertEquals(gold + 48_500 - 52_430, c.hero().gold);
        assertEquals(5, c.hero().army.countOf(25));
        assertEquals(1, c.catalog().get(25).lifeWeeks());
        assertNull(c.takeWeekReport());
        assertTrue(c.state().defeat);
        checkShip(c, 2, 54, true);
    }

    @Test
    void saveAtSeaAndLoadOldSaveAfterLanding(@TempDir Path dir) throws IOException {
        Path file = dir.resolve("autosave.json");
        Campaign c = aboard();
        steps(c, 0, -1, 2);
        CampaignSave.write(file, c.state());
        c = Campaign.resume(CampaignSave.read(file), Content.load(), 42, file);
        checkShip(c, 2, 52, true);
        assertEquals(BLOCKED, c.move(0, -1).outcome());
        steps(c, 0, 1, 2);
        steps(c, 1, 0, 1);
        c.saveAutosave();
        var json = JsonParser.parseString(Files.readString(file)).getAsJsonObject();
        json.remove("aboardShip");
        Files.writeString(file, json.toString());
        c = Campaign.resume(CampaignSave.read(file), Content.load(), 42, file);
        checkShip(c, 2, 54, false);
        steps(c, -1, 0, 1);
        checkShip(c, 2, 54, true);
    }

    @Test
    void openBridgeDoesNotOverwriteMooredShipOnResume() throws IOException {
        Campaign c = aboard();
        c.openGate("a");
        int[] cell = c.object("gate", "a").cells()[0];
        c.state().x = c.state().shipX = cell[0];
        c.state().y = c.state().shipY = cell[1];
        steps(c, 1, 0, 1);
        assertEquals(WorldMap.BRIDGE, c.state().shipUnder);
        c = Campaign.resume(CampaignSave.fromDto(CampaignSave.toDto(c.state())), Content.load(), 42, null);
        checkShip(c, cell[0], cell[1], false);
        steps(c, -1, 0, 1);
        assertTrue(c.isAboardShip());
        assertEquals(WorldMap.BRIDGE, c.tileAt(c.x(), c.y()));
    }
}
