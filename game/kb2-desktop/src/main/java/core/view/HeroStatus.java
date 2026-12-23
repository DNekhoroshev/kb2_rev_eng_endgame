package core.view;

import core.campaign.malgrimia.Campaign;
import core.model.Hero;
import core.model.Inventory;

/** Экран V по FUN_1000_20f7. Подписи и рамки уже есть в STATUS.PIC. */
final class HeroStatus {
    // Смещения в видеопамяти из DS:0AC2, переведённые в пиксели.
    private static final int[] ARTIFACT_X = {8, 104, 296, 392};

    private HeroStatus() {
    }

    static void draw(Canvas canvas, Assets assets, Campaign campaign) {
        canvas.blitIndexed(assets.screen("STATUS"), Canvas.W, Canvas.H, 0, 0, Canvas.W, Canvas.H, false);
        canvas.text("Нажмите любую клавишу для выхода", 16, 8, Canvas.WHITE);
        Hero hero = campaign.hero();
        for (int i = 0; i < Inventory.ARTIFACT_TILES.length; i++) {
            if (hero.inventory.artifacts[i]) {
                canvas.blitSprite(assets.tileSprite(Inventory.ARTIFACT_TILES[i]), ARTIFACT_X[i], 262, 96, 60, false);
            }
        }

        value(canvas, 30, hero.command());
        value(canvas, 50, hero.gold);
        value(canvas, 60, hero.weeklyIncome);
        value(canvas, 70, hero.army.statusExpenses(campaign.catalog()));
        value(canvas, 90, hero.magicPower);
        value(canvas, 100, hero.spells.capacity());
        value(canvas, 120, hero.tornadoes);
        int parts = campaign.state().ancientMapParts;
        if (parts < 0) {
            canvas.text("?", 568, 130, Canvas.WHITE);
        } else {
            value(canvas, 130, parts);
        }
    }

    private static void value(Canvas canvas, int y, long number) {
        String text = Long.toString(number);
        canvas.text(text, Math.max(496, 576 - text.length() * 8), y, Canvas.WHITE);
    }
}
