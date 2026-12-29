package core.view;

import com.badlogic.gdx.Input.Keys;
import core.campaign.malgrimia.Campaign;
import core.campaign.malgrimia.CampaignSave;
import core.campaign.malgrimia.Content;
import core.legacy.LegacyResources;
import core.legacy.SaveImporter;
import core.legacy.TroopRecords;
import core.model.Army;
import core.model.battle.Battle;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.io.TempDir;

import java.io.IOException;
import java.nio.file.Path;
import java.util.List;

import static org.junit.jupiter.api.Assertions.*;

class ArmyDialogTest {
    private Campaign campaign;
    private Army army;
    private ArmyDialog dialog;
    private final Assets assets = new Assets();
    private final Canvas canvas = new Canvas(assets.font());

    @BeforeEach
    void открытьАрмию() throws IOException {
        campaign = Campaign.start(SaveImporter.load(LegacyResources.bytes("TESTSAVE.KB2")),
                Content.load(), TroopRecords.load(), 42, true, null);
        army = campaign.hero().army;
        for (int i = 0; i < Army.SIZE; i++) {
            army.set(i, null);
        }
        army.set(0, new Army.Stack(2, 70));
        army.set(3, new Army.Stack(6, 14));
        dialog = new ArmyDialog(campaign);
    }

    private void keys(int... sequence) {
        for (int key : sequence) {
            assertFalse(dialog.poll(k -> k == key));
        }
    }

    private void draw() {
        canvas.clear(Canvas.BLACK);
        dialog.draw(canvas, assets);
    }

    private void строка(String text, int x, int y, int background) {
        Canvas expected = new Canvas(assets.font());
        expected.clear(background);
        expected.text(text, 0, 0, Canvas.WHITE);
        for (int dy = 0; dy < 8; dy++) {
            for (int dx = 0; dx < text.length() * 8; dx++) {
                assertEquals(expected.rgbAt(dx, dy), canvas.rgbAt(x + dx, y + dy), text);
            }
        }
    }

    @Test
    void карточкиПоказываютСуммыПодчинениеИСрокМурлантов() {
        campaign.hero().authority = 340;
        campaign.hero().tempAuthority = 10;
        army.set(1, new Army.Stack(30, 2));
        army.set(4, new Army.Stack(25, 1));
        campaign.catalog().put(campaign.catalog().get(25).withLifeWeeks(7));
        draw();
        строка("БОЕВОЙ РАСЧЕТ", 240, 24, Canvas.EGA[4]);
        строка("ТУЗЕМЦЫ   70", 120, 32, Canvas.BLACK);
        строка("Удар  :70", 240, 48, Canvas.BLACK);
        строка("Защита:350", 240, 56, Canvas.BLACK);
        строка("Контролируются", 120, 72, Canvas.BLACK);
        строка("Вышли из-под контроля", 120, 132, Canvas.EGA[4]);
        строка("Недели: 7", 320, 252, Canvas.BLACK);
    }

    @Test
    void табСначалаВыбираетРезервАВыходЗакрываетПоОдномуУровню() {
        List<Army.Stack> before = army.stacks();
        keys(Keys.NUM_1, Keys.TAB, Keys.NUM_1);
        assertEquals(before, army.stacks());
        assertEquals(before.getFirst(), army.get(0));
        draw();
        строка("БОЕВОЙ РЕЗЕРВ", 352, 240, Canvas.EGA[4]);
        строка("2) ВИТЯЗИ", 24, 264, Canvas.BLACK);
        keys(Keys.TAB);
        draw();
        строка("БОЕВОЙ РАСЧЕТ", 40, 240, Canvas.EGA[4]);
        keys(Keys.ESCAPE, Keys.NUM_2);
        assertEquals(before.get(1), army.get(3));
        assertTrue(dialog.poll(k -> k == Keys.ESCAPE));
    }

    @Test
    void переносПоНомеруСтрокиИспользуетПервыйСвободныйСлотИМеняетАктивнуюКолонку() {
        Army.Stack second = army.get(3);
        army.set(5, new Army.Stack(8, 22));
        army.set(9, new Army.Stack(5, 19));
        int time = campaign.dayPoints();
        keys(Keys.TAB, Keys.TAB, Keys.NUM_0, Keys.NUM_3, Keys.NUM_6, Keys.NUMPAD_2);
        assertNull(army.get(3));
        assertSame(second, army.get(6));
        keys(Keys.NUM_2);
        assertSame(second, army.get(1));
        assertNull(army.get(6));
        assertEquals(time, campaign.dayPoints());
    }

    private void заполнитьАрмию() {
        for (int i = 0; i < Army.SIZE; i++) {
            army.set(i, new Army.Stack(i, i + 1));
        }
    }

    @Test
    void приПолныхРядахШестаяСтрокаПозволяетОбменятьДваОтряда() {
        заполнитьАрмию();
        List<Army.Stack> before = army.stacks();
        keys(Keys.TAB, Keys.NUM_1);
        assertEquals(before, army.stacks());
        keys(Keys.TAB, Keys.NUM_3);
        draw();
        строка("6) ТУЗЕМЦЫ", 336, 296, Canvas.BLACK);
        keys(Keys.NUMPAD_5);
        assertSame(before.get(2), army.get(9));
        assertSame(before.get(9), army.get(2));
        assertEquals(Army.SIZE, army.stacks().size());
    }

    @Test
    void отменаШестойСтрокиИВыходИзПанелиНеТеряютОтряд() {
        заполнитьАрмию();
        List<Army.Stack> before = army.stacks();
        keys(Keys.TAB, Keys.TAB, Keys.NUM_1, Keys.NUM_6);
        assertEquals(before, army.stacks());
        keys(Keys.NUM_4, Keys.ESCAPE);
        assertTrue(dialog.poll(k -> k == Keys.ESCAPE));
        assertEquals(before, army.stacks());
    }

    @Test
    void послеЗагрузкиОтрядОстаётсяВРезервеДоВызоваВБою(@TempDir Path dir) throws IOException {
        keys(Keys.TAB, Keys.TAB, Keys.NUM_2, Keys.ESCAPE);
        assertTrue(dialog.poll(k -> k == Keys.ESCAPE));
        Path save = dir.resolve("autosave.json");
        CampaignSave.write(save, campaign.state());
        Campaign loaded = Campaign.resume(CampaignSave.read(save), Content.load(), 42, save);
        loaded.hero().siegeEngine = true;
        Battle battle = loaded.beginGarrisonBattle("G1");
        assertEquals(1, battle.heroes().size());
        assertEquals(2, battle.heroes().getFirst().type.id());
        assertEquals(1, battle.reserve().size());
        assertEquals(6, battle.reserve().getFirst().type.id());
        assertEquals(14, battle.reserve().getFirst().count);
    }

    @Test
    void пустойРасчетМожноПополнитьИзРезерва() {
        army.swap(0, 9);
        army.set(3, null);
        keys(Keys.TAB, Keys.NUM_1);
        assertEquals(new Army.Stack(2, 70), army.get(0));
        assertNull(army.get(9));
        army.set(0, null);
        draw();
        строка("ВОЙСКО ОТСУТСТВУЕТ !", 184, 150, Canvas.BLACK);
        assertTrue(dialog.poll(k -> k == Keys.ANY_KEY));
    }
}
