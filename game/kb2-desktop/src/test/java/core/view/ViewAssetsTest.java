package core.view;

import core.legacy.LegacyResources;
import core.legacy.SaveImporter;
import core.legacy.TroopRecords;
import core.campaign.malgrimia.Campaign;
import core.campaign.malgrimia.Content;
import core.model.WorldMap;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.io.TempDir;

import javax.imageio.ImageIO;
import java.awt.image.BufferedImage;
import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNotNull;
import static org.junit.jupiter.api.Assertions.assertTrue;

class ViewAssetsTest {

    @Test
    void статусГерояПоказываетВсеВосемьТекущихЗначений() throws IOException {
        Campaign c = Campaign.start(SaveImporter.load(LegacyResources.bytes("TESTSAVE.KB2")),
                Content.load(), TroopRecords.load(), 42, true, null);
        Assets assets = new Assets();
        assertEquals(Canvas.W * Canvas.H, assets.screen("STATUS").length);
        Canvas canvas = new Canvas(assets.font());
        c.hero().tempAuthority = 100;
        c.hero().mana = 1;
        c.hero().tornadoes = 7;
        HeroStatus.draw(canvas, assets, c);
        строкаСтатуса(canvas, assets, 30, "21401");
        строкаСтатуса(canvas, assets, 50, "7365614");
        строкаСтатуса(canvas, assets, 60, "48500");
        строкаСтатуса(canvas, assets, 70, "52430");
        строкаСтатуса(canvas, assets, 90, "32");
        строкаСтатуса(canvas, assets, 100, "50");
        строкаСтатуса(canvas, assets, 120, "7");
        строкаСтатуса(canvas, assets, 130, "2");

        c.hero().gold = 0;
        c.hero().army.set(0, null);
        c.state().ancientMapParts = -1;
        HeroStatus.draw(canvas, assets, c);
        строкаСтатуса(canvas, assets, 50, "0");
        строкаСтатуса(canvas, assets, 70, "42430");
        строкаСтатуса(canvas, assets, 130, "?");
    }

    private static void строкаСтатуса(Canvas canvas, Assets assets, int y, String expected) {
        String padded = " ".repeat(10 - expected.length()) + expected;
        for (int x = 0; x < 80; x++) {
            for (int row = 0; row < 8; row++) {
                boolean ink = assets.font().pixel(padded.charAt(x / 8), x % 8, row);
                assertEquals(ink ? Canvas.WHITE : Canvas.BLACK, canvas.rgbAt(496 + x, y + row),
                        "Строка " + y + ", ожидается " + expected);
            }
        }
    }

    @Test
    void цветаОбзораЗемлиПоОригинальнойПалитре() {
        assertEquals(Canvas.BLACK, ContinentMap.color(Campaign.UNKNOWN_TILE));
        assertEquals(Canvas.GREEN, ContinentMap.color(WorldMap.GRASS));
        for (int mask = 0; mask < 16; mask++) {
            assertEquals(Canvas.EGA[14], ContinentMap.color(0x20 | mask));
            assertEquals(Canvas.EGA[9], ContinentMap.color(0x30 | mask));
            assertEquals(Canvas.EGA[2], ContinentMap.color(0x40 | mask));
            assertEquals(Canvas.EGA[6], ContinentMap.color(0x50 | mask));
        }
        assertEquals(Canvas.WHITE, ContinentMap.color(WorldMap.SHIP));
        assertEquals(Canvas.EGA[13], ContinentMap.color(WorldMap.TOWN));
        assertEquals(Canvas.EGA[13], ContinentMap.color(WorldMap.DWELLING));
        assertEquals(Canvas.DARK_GRAY, ContinentMap.color(WorldMap.CASTLE_GATE));
        assertEquals(Canvas.GRAY, ContinentMap.color(WorldMap.BRIDGE));
    }

    @Test
    void loadsOriginalResourcesFromClasspath() throws IOException {
        Assets assets = new Assets();
        assertNotNull(assets.screen("TITL"));
        assertEquals(Canvas.W * Canvas.H, assets.screen("TITL").length);
        assertNotNull(assets.screen("YOULOSE"));
        assertNotNull(assets.tileSprite(0x00));
        assertNotNull(assets.tileSprite(0x06));
        assertNotNull(assets.tileSprite(0x0E), "корабль у берега");
        assertNotNull(assets.tileSprite(0x0F), "герой в лодке");
        assertNotNull(assets.tileSprite(0x3F));
        assertNotNull(assets.tileSprite(0x2F));
        assertNotNull(assets.tileSprite(0x4F));
        assertNotNull(assets.tileSprite(0x5F));
        assertNotNull(assets.tileSprite(0x90), "чёрная скала");
        assertNotNull(assets.tileSprite(0x91), "запертые врата");
        assertNotNull(assets.tileSprite(0x93), "омут");
        assertNotNull(assets.troopSprite(0));
        assertNotNull(assets.troopSprite(23));
    }

    @Test
    void bundledSaveAndTroopsAvailableFromClasspath() throws IOException {
        assertEquals(7_365_614, SaveImporter.load(LegacyResources.bytes("TESTSAVE.KB2")).hero().gold);
        assertEquals("ДРАКОНЫ", TroopRecords.load().get(23).name());
    }

    @Test
    void наядыИспользуютВстроенныйПрозрачныйСпрайт() throws IOException {
        var resource = Assets.class.getResource("/assets/malgrimia/troop30.png");
        assertNotNull(resource);
        BufferedImage image = ImageIO.read(resource);
        assertEquals(96, image.getWidth());
        assertEquals(60, image.getHeight());
        Assets.Sprite sprite = new Assets().troopSprite(30);
        assertNotNull(sprite.rgb());
        int visible = 0;
        for (int pixel : sprite.rgb()) {
            int alpha = pixel >>> 24;
            assertTrue(alpha == 0 || alpha == 255);
            if (alpha == 255) {
                visible++;
            }
        }
        assertTrue(visible > 0 && visible < 96 * 60);
    }

    @Test
    void newMalgrimiaTroopsFallBackToRecoloredSprites() {
        Assets assets = new Assets();
        for (int id : new int[]{31, 32, 33, 40}) {
            Assets.Sprite s = assets.troopSprite(id);
            assertNotNull(s, "спрайт отряда " + id);
            assertNotNull(s.indexed());
            assertEquals(96 * 60, s.indexed().length);
            int transparent = 0;
            for (byte b : s.indexed()) {
                if ((b & 0xFF) == 10) {
                    transparent++;
                }
                assertTrue((b & 0xFF) < 16);
            }
            assertTrue(transparent > 0, "прозрачность сохранена");
        }
    }

    @Test
    void externalPngOverridesBundledSprite(@TempDir Path dir) throws IOException {
        Path spriteDir = dir.resolve("assets/malgrimia");
        Files.createDirectories(spriteDir);
        BufferedImage img = new BufferedImage(96, 60, BufferedImage.TYPE_INT_ARGB);
        for (int y = 0; y < 60; y++) {
            for (int x = 0; x < 96; x++) {
                img.setRGB(x, y, (x + y) % 2 == 0 ? 0xFF12AB34 : 0x00000000);
            }
        }
        ImageIO.write(img, "png", spriteDir.resolve("troop30.png").toFile());
        Assets assets = new Assets(dir);
        Assets.Sprite s = assets.troopSprite(30);
        assertNotNull(s.rgb());
        assertEquals(0xFF12AB34, s.rgb()[0]);
        assertEquals(0, s.rgb()[1] >>> 24);
        assertEquals(96 * 60, s.rgb().length);
    }

    @Test
    void canvasDrawsTextAndWraps() {
        Assets assets = new Assets();
        Canvas canvas = new Canvas(assets.font());
        canvas.clear(Canvas.BLACK);
        canvas.text("ПРОВЕРКА", 10, 10, Canvas.YELLOW);
        canvas.fillRect(0, 30, 100, 20, Canvas.DARK_BLUE);
        canvas.rect(0, 30, 100, 20, Canvas.GRAY);
        canvas.blitSprite(assets.troopSprite(30), 0, 60, 96, 60, true);
        var lines = Canvas.wrap("один два три четыре пять шесть семь восемь", 10);
        assertTrue(lines.size() > 1);
        for (String line : lines) {
            assertTrue(line.length() <= 10, line);
        }
        assertNotNull(assets.troopSprite(40));
        assertFalse(DesktopLauncher.findSaveDir().toString().isBlank());
    }
}
