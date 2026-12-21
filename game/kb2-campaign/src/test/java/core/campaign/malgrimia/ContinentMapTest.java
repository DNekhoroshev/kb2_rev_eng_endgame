package core.campaign.malgrimia;

import com.google.gson.JsonParser;
import core.model.WorldMap;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.io.TempDir;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;

import static core.campaign.malgrimia.Campaign.Outcome.*;
import static core.campaign.malgrimia.Campaign.UNKNOWN_TILE;
import static org.junit.jupiter.api.Assertions.*;

class ContinentMapTest {
    private static Campaign start() throws IOException {
        return Campaign.start(TestSupport.dima(), Content.load(), TestSupport.originalTroops(), 42, true, null);
    }

    private static Campaign visit() throws IOException {
        Campaign c = start();
        assertEquals(MOVED, c.move(0, -1).outcome());
        assertEquals(MOVED, c.move(0, -1).outcome());
        assertEquals(FORTRESS, c.move(0, -1).outcome());
        assertTrue(c.canVisitLandOwner());
        return c;
    }

    @Test
    void разведкаНаВысадкеИПослеШага() throws IOException {
        Campaign c = start();
        assertEquals(25, c.state().explored.cardinality());
        assertEquals(c.tileAt(8, 63), c.overviewTile(8, 63, false));
        assertEquals(UNKNOWN_TILE, c.overviewTile(63, 8, true));
        assertEquals(UNKNOWN_TILE, c.overviewTile(10, 58, true));
        assertEquals(MOVED, c.move(0, -1).outcome());
        assertEquals(30, c.state().explored.cardinality());
        assertEquals(WorldMap.CASTLE_GATE, c.overviewTile(10, 58, false));
        assertEquals(c.tileAt(8, 63), c.overviewTile(8, 63, false));
        assertEquals(BLOCKED, c.move(1, 1).outcome());
        assertEquals(30, c.state().explored.cardinality());
    }

    @Test
    void разведанныйРельефМеняетсяПослеРаботыЗемлекопа() throws IOException {
        Campaign c = start();
        assertEquals(WorldMap.GRASS, c.overviewTile(10, 60, false));
        assertTrue(c.useWorker(Campaign.Worker.DIGGER, 0, -1));
        assertEquals(WorldMap.bank(WorldMap.WATER), WorldMap.bank(c.overviewTile(10, 60, false)));
        assertEquals(25, c.state().explored.cardinality());
    }

    @Test
    void покупкаОдинРазПоПолнойЦенеБезОрудия() throws IOException {
        Campaign c = visit();
        c.hero().siegeEngine = false;
        int time = c.dayPoints();
        int steps = c.state().marketSteps;
        c.hero().gold = 17_999;
        assertFalse(c.buyContinentMap());
        assertEquals(17_999, c.hero().gold);
        assertFalse(c.ownsContinentMap());
        c.hero().gold = 18_000;
        assertTrue(c.buyContinentMap());
        assertEquals(0, c.hero().gold);
        c.hero().gold = 20_000;
        assertFalse(c.buyContinentMap());
        assertEquals(20_000, c.hero().gold);
        assertEquals(time, c.dayPoints());
        assertEquals(steps, c.state().marketSteps);
        assertFalse(c.hero().siegeEngine);
    }

    @Test
    void хозяинДоступенТолькоУВоротG1ДоШтурма() throws IOException {
        Campaign c = start();
        long gold = c.hero().gold;
        assertFalse(c.buyContinentMap());
        c = visit();
        c.state().aboardShip = true;
        assertFalse(c.buyContinentMap());
        c.state().aboardShip = false;
        c.state().done.add("fortress:G1");
        assertFalse(c.buyContinentMap());
        assertEquals(BLOCKED, c.move(0, -1).outcome());
        c.state().done.clear();
        c.state().castleStage = 1;
        assertFalse(c.buyContinentMap());
        c.state().castleStage = 0;
        c.beginGarrisonBattle("G1");
        assertFalse(c.buyContinentMap());
        assertEquals(gold, c.hero().gold);
    }

    @Test
    void полнаяКартаНеМеняетРазведкуИОтражаетОткрытиеПереправ() throws IOException {
        Campaign c = visit();
        assertTrue(c.buyContinentMap());
        var before = c.state().explored.clone();
        for (int y = 0; y < WorldMap.SIZE; y++) {
            for (int x = 0; x < WorldMap.SIZE; x++) {
                assertEquals(c.tileAt(x, y), c.overviewTile(x, y, true));
            }
        }
        assertEquals(before, c.state().explored);
        assertEquals(UNKNOWN_TILE, c.overviewTile(49, 13, false));
        c.openGate("a");
        assertEquals(WorldMap.BRIDGE, c.overviewTile(13, 49, true));
        assertEquals(UNKNOWN_TILE, c.overviewTile(13, 49, false));
    }

    @Test
    void автосохранениеПомнитОбаРежимаИСтарыйФормат(@TempDir Path dir) throws IOException {
        Campaign c = visit();
        assertTrue(c.buyContinentMap());
        Path file = dir.resolve("autosave.json");
        CampaignSave.write(file, c.state());
        Campaign loaded = Campaign.resume(CampaignSave.read(file), Content.load(), 42, file);
        assertEquals(c.state().explored, loaded.state().explored);
        assertTrue(loaded.ownsContinentMap());
        assertEquals(WorldMap.CASTLE_GATE, loaded.overviewTile(49, 13, true));
        assertEquals(UNKNOWN_TILE, loaded.overviewTile(49, 13, false));
        assertEquals(c.hero().gold, loaded.hero().gold);

        var old = JsonParser.parseString(Files.readString(file)).getAsJsonObject();
        old.remove("explored");
        old.remove("ownsContinentMap");
        Files.writeString(file, old.toString());
        Campaign legacy = Campaign.resume(CampaignSave.read(file), Content.load(), 42, file);
        assertFalse(legacy.ownsContinentMap());
        assertEquals(25, legacy.state().explored.cardinality());
        assertEquals(UNKNOWN_TILE, legacy.overviewTile(8, 63, true));
        assertEquals(WorldMap.CASTLE_GATE, legacy.overviewTile(10, 58, false));
    }

    @Test
    void крайКартыИВодоворот() throws IOException {
        Campaign c = start();
        c.state().x = 65;
        c.state().y = 0;
        c = Campaign.resume(c.state(), Content.load(), 42, null);
        assertEquals(c.tileAt(61, 4), c.overviewTile(61, 4, false));
        assertEquals(UNKNOWN_TILE, c.overviewTile(60, 4, false));
        c.state().x = 43;
        c.state().y = 21;
        assertEquals(TRAP, c.move(0, 1).outcome());
        assertEquals(c.tileAt(43, 22), c.overviewTile(43, 22, false));
        assertEquals(c.tileAt(46, 26), c.overviewTile(46, 26, false));
    }
}
