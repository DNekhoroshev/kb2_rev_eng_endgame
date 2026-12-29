package core.view;

import core.campaign.malgrimia.Campaign;
import core.model.Hero;

/** Общая рамка, строка подсказок и индикаторы пирамиды и экрана армии. */
final class MapDialogFrame {
    static final int MAP_X = 8;
    static final int MAP_Y = 22;
    private static final int[] MAGIC_MASKS = {8, 2, 12, 3, 6, 7, 9, 13, 10, 14, 11};
    private static final int[] MAP_MASKS = {8, 12, 13, 14, 11, 15};
    private static final int[] GOLD_LEVELS = {2_000, 5_000, 10_000, 20_000, 50_000, 75_000,
            100_000, 150_000, 200_000, 500_000, 800_000};
    private static final int[] GOLD_MASKS = {8, 1, 9, 2, 3, 10, 11, 7, 12, 13, 14, 15};

    private MapDialogFrame() {
    }

    static void draw(Canvas c, Assets assets, Campaign campaign, String hint) {
        c.rect(4, 2, 592, 324, Canvas.WHITE);
        c.rect(5, 3, 590, 322, Canvas.GRAY);
        c.rect(6, 4, 588, 320, Canvas.GRAY);
        c.rect(7, 5, 586, 318, Canvas.WHITE);
        c.fillRect(8, 16, 584, 6, Canvas.GRAY);
        c.fillRect(8, 18, 584, 2, Canvas.WHITE);
        c.fillRect(488, MAP_Y, 8, 300, Canvas.GRAY);
        c.fillRect(491, MAP_Y, 2, 300, Canvas.WHITE);
        c.text(hint, 16, 7, Canvas.WHITE);
        String time = ":" + campaign.dayPoints();
        c.text(time, 592 - time.length() * 8, 7, Canvas.WHITE);
        drawIndicators(c, assets, campaign);
    }

    // Цветовые плоскости SUBJECT2.PIC по FUN_1968_00cf, FUN_1968_0256 и FUN_1968_22ab.
    private static void drawIndicators(Canvas c, Assets assets, Campaign campaign) {
        Hero h = campaign.hero();
        int magic = (h.magicPower + 1) / 2;
        int wealth = 0;
        while (wealth < GOLD_LEVELS.length && h.gold >= GOLD_LEVELS[wealth]) {
            wealth++;
        }
        int parts = Math.clamp(campaign.state().ancientMapParts, 0, 5);
        icon(c, assets, 0, 0x11, campaign.state().contractId == null ? 9 : 15);
        icon(c, assets, 1, 0x10, h.siegeEngine ? 15 : 8);
        icon(c, assets, 2, 0x13, magic < MAGIC_MASKS.length ? MAGIC_MASKS[magic] : 15);
        icon(c, assets, 3, 0x15, GOLD_MASKS[wealth]);
        icon(c, assets, 4, 0x14, MAP_MASKS[parts]);
    }

    private static void icon(Canvas c, Assets assets, int row, int tile, int mask) {
        c.blitIndicator(assets.tileSprite(tile), 496, MAP_Y + row * 60, mask);
    }
}
