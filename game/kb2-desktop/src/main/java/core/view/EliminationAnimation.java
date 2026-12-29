package core.view;

import core.model.battle.Battle;
import core.model.battle.BattleStack;

import java.util.List;

/** FUN_1ece_1a0e: след из перекрывающихся силуэтов до противоположного края поля. */
final class EliminationAnimation {
    private static final int STEP = 32;
    private static final float STAMP_SECONDS = 0.04f;
    private static final float CLEAR_SECONDS = 0.08f;
    private final List<Battle.Elimination> events;
    private int index;
    private float elapsed;

    EliminationAnimation(Battle battle) {
        events = battle.eliminations();
    }

    boolean active() {
        return index < events.size();
    }

    Battle.Elimination current() {
        return events.get(index);
    }

    private int stamps() {
        int x = current().fallen().x();
        return 3 * Math.max(x, Battle.COLS - 1 - x);
    }

    void advance(float delta) {
        elapsed += delta;
        while (active()) {
            float duration = stamps() * STAMP_SECONDS + CLEAR_SECONDS;
            if (elapsed < duration) {
                return;
            }
            elapsed -= duration;
            index++;
        }
        elapsed = 0;
    }

    void draw(Canvas canvas, Assets assets, int originX, int originY) {
        int plane = (int) (elapsed * 4 / STAMP_SECONDS);
        int last = plane / 4;
        if (last >= stamps()) {
            return; // Короткая пауза на очищенном поле перед следующим событием или итогом боя.
        }
        BattleStack.Snapshot fallen = current().fallen();
        Assets.Sprite sprite = assets.troopSprite(fallen.type().id());
        int step = fallen.x() < Battle.COLS / 2 ? STEP : -STEP;
        for (int i = 0; i <= last; i++) {
            // Последний отпечаток заполняется по плоскостям EGA (1, 2, 4, 8).
            int mask = i < last ? 15 : (1 << (plane % 4 + 1)) - 1;
            canvas.blitSilhouette(sprite, originX + i * step, originY, fallen.enemy(), mask);
        }
    }
}
