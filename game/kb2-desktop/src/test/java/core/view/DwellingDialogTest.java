package core.view;

import com.badlogic.gdx.Input.Keys;
import core.campaign.malgrimia.Campaign;
import core.campaign.malgrimia.Content;
import core.legacy.LegacyResources;
import core.legacy.SaveImporter;
import core.legacy.TroopRecords;
import core.model.Army;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;

import java.io.IOException;

import static org.junit.jupiter.api.Assertions.*;

class DwellingDialogTest {
    private Campaign campaign;
    private DwellingDialog dialog;

    @BeforeEach
    void открытьПирамиду() throws IOException {
        campaign = Campaign.start(SaveImporter.load(LegacyResources.bytes("TESTSAVE.KB2")),
                Content.load(), TroopRecords.load(), 42, true, null);
        campaign.hero().army.set(9, new Army.Stack(30, 1));
        campaign.hero().authority = 350 * 15;
        campaign.hero().tempAuthority = 0;
        campaign.hero().gold = 100_000;
        campaign.state().dwellingStock.put("d30", 20);
        dialog = new DwellingDialog(campaign, "d30");
    }

    private void keys(int... sequence) {
        for (int key : sequence) {
            assertFalse(dialog.poll(k -> k == key));
        }
    }

    @Test
    void вводРедактированиеИПовторныйНаём() {
        keys(Keys.NUM_1, Keys.NUMPAD_8, Keys.BACKSPACE, Keys.NUMPAD_2, Keys.NUMPAD_ENTER);
        assertEquals(13, campaign.hero().army.countOf(30));
        assertEquals(46_000, campaign.hero().gold);
        assertEquals(8, campaign.dwellingStock("d30"));
        keys(Keys.ENTER, Keys.NUM_0, Keys.ENTER);
        assertEquals(13, campaign.hero().army.countOf(30));
        keys(Keys.M);
        assertEquals(15, campaign.hero().army.countOf(30));
        assertEquals(6, campaign.dwellingStock("d30"));
    }

    @Test
    void отказСохраняетВводДляИсправленияВыходНеПокупает() {
        keys(Keys.NUM_1, Keys.NUM_5, Keys.ENTER);
        assertEquals(100_000, campaign.hero().gold);
        assertEquals(20, campaign.dwellingStock("d30"));
        keys(Keys.BACKSPACE, Keys.ENTER);
        assertEquals(2, campaign.hero().army.countOf(30));
        keys(Keys.NUM_9);
        assertTrue(dialog.poll(k -> k == Keys.ESCAPE));
        assertEquals(2, campaign.hero().army.countOf(30));
    }

    @Test
    void поверхКартыВиденОтрядАВнизуДанныеИВвод() {
        Assets assets = new Assets();
        Canvas canvas = new Canvas(assets.font());
        canvas.clear(Canvas.GREEN);
        keys(Keys.NUM_3);
        dialog.draw(canvas, assets);
        assertEquals(Canvas.GREEN, canvas.rgbAt(100, 100));
        Canvas expected = new Canvas(assets.font());
        expected.clear(Canvas.GREEN);
        expected.blitSprite(assets.troopSprite(30), 200, 142, 96, 60, true);
        for (int y = 142; y < 202; y++) {
            for (int x = 200; x < 296; x++) {
                assertEquals(expected.rgbAt(x, y), canvas.rgbAt(x, y));
            }
        }
        expected.clear(Canvas.BLACK);
        expected.text("НАЯДЫ", 16, 240, Canvas.WHITE);
        expected.text("Деньги: $100000", 336, 240, Canvas.WHITE);
        expected.text("Имеется: 20", 16, 256, Canvas.WHITE);
        expected.text("Стоимость: $4500", 128, 256, Canvas.WHITE);
        expected.text("Движение: 3", 16, 280, Canvas.WHITE);
        expected.text("Защита  : 350", 16, 288, Canvas.WHITE);
        expected.text("Удар    : 150", 16, 296, Canvas.WHITE);
        expected.text("Летает? : Нет", 16, 304, Canvas.WHITE);
        expected.text("Вы можете нанять: 14", 288, 280, Canvas.WHITE);
        expected.text("Сколько? 3", 360, 304, Canvas.WHITE);
        for (int y = 232; y < 320; y++) {
            for (int x = 8; x < 488; x++) {
                assertEquals(expected.rgbAt(x, y), canvas.rgbAt(x, y));
            }
        }
    }
}
