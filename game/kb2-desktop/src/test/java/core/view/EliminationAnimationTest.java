package core.view;

import com.badlogic.gdx.Input.Keys;
import core.model.Army;
import core.model.Spell;
import core.model.SpellBook;
import core.model.TroopCatalog;
import core.model.TroopType;
import core.model.battle.Battle;
import core.model.battle.BattleSettings;
import org.junit.jupiter.api.Test;

import java.util.List;
import java.util.Set;

import static org.junit.jupiter.api.Assertions.*;

class EliminationAnimationTest {
    private final Assets assets = new Assets();
    private final Canvas canvas = new Canvas(assets.font());

    private static Battle battle(boolean enemyFirst, int heroes, int enemies) {
        TroopType archer = new TroopType(5, "Лучники", 10, 1, false, 1, 5, 10, 30, 0, 0, Set.of());
        Army army = new Army();
        army.set(0, new Army.Stack(5, heroes));
        army.set(1, new Army.Stack(5, heroes));
        var enemy = new Battle.Enemy(archer, enemies);
        SpellBook book = new SpellBook();
        book.setCount(Spell.LIGHTNING, 1);
        Battle b = new Battle(army, new TroopCatalog(List.of(archer)), List.of(enemy, enemy),
                new BattleSettings(5000, 0, 99, 1), book, List.of(),
                n -> n == 30 && !enemyFirst ? 15 : 0);
        b.start();
        return b;
    }

    @Test
    void потериБезУничтоженияИОтступлениеНеЗапускаютЭффект() {
        Battle b = battle(false, 1, 5);
        BattleController ui = new BattleController(b);
        assertTrue(b.shoot(b.enemies().getFirst()));
        assertEquals(4, b.enemies().getFirst().count);
        b.retreat();
        assertFalse(ui.animation.active());
    }

    @Test
    void выстрелИЗаклинаниеДаютПоОднойАнимацииДажеПриПобеде() {
        Battle b = battle(false, 10, 1);
        BattleController ui = new BattleController(b);
        ui.press(Keys.S);
        ui.press(Keys.ENTER);
        assertTrue(ui.animation.active());
        assertEquals(4, ui.animation.current().fallen().y());
        ui.press(Keys.E);
        assertEquals(0, b.enemyTurns());
        ui.animation.advance(0.7f);
        assertFalse(ui.animation.active());
        ui.press(Keys.U);
        ui.press(Keys.ENTER);
        ui.press(Keys.ENTER);
        assertTrue(ui.animation.active());
        assertEquals(Battle.State.WON, b.state());
        assertEquals(3, ui.animation.current().fallen().y());
        ui.animation.advance(0.7f);
        assertFalse(ui.animation.active());
        assertEquals(2, b.eliminations().size());
    }

    @Test
    void двеГибелиВПервомХодуВрагаПоказываютсяВПорядкеУдаров() {
        Battle b = battle(true, 1, 10);
        assertEquals(Battle.State.LOST, b.state());
        BattleController ui = new BattleController(b);
        assertTrue(ui.animation.active());
        assertEquals(0, ui.animation.current().fallen().y());
        assertEquals(3, ui.animation.current().survivors().size());
        assertEquals(1, ui.animation.current().survivors().getFirst().count());
        ui.animation.advance(0.7f);
        assertEquals(1, ui.animation.current().fallen().y());
        assertEquals(2, ui.animation.current().survivors().size());
        ui.animation.advance(0.7f);
        assertFalse(ui.animation.active());
    }

    @Test
    void направлениеЗависитОтКолонкиАСледИсчезаетЦеликом() {
        for (int x = 0; x < Battle.COLS; x++) {
            Battle b = battle(false, 10, 1);
            BattleController ui = new BattleController(b);
            var target = b.enemies().getFirst();
            target.x = x;
            assertTrue(b.shoot(target));
            int direction = x < 3 ? 1 : -1;
            ui.animation.advance(0.155f); // Четыре белых отпечатка с шагом в треть клетки.
            BattleRenderer.draw(canvas, assets, ui, true);
            assertTrue(whitePixels(x) > 100);
            assertTrue(whitePixels(x + direction) > 100);
            assertEquals(0, whitePixels(x + 2 * direction));
            int distance = Math.max(x, 5 - x);
            ui.animation.advance(distance * 0.12f - 0.155f + 0.02f);
            assertTrue(ui.animation.active());
            BattleRenderer.draw(canvas, assets, ui, true);
            byte[] grass = assets.tileSprite(0).indexed();
            for (int i = 0; i < 576; i++) {
                for (int j = 0; j < 60; j++) {
                    assertEquals(Canvas.EGA[grass[j * 96 + i % 96]], canvas.rgbAt(32 + i, 258 + j));
                }
            }
            ui.animation.advance(0.08f);
            assertFalse(ui.animation.active());
        }
    }

    private int whitePixels(int column) {
        int white = 0;
        for (int x = 0; x < 96; x++) {
            for (int y = 258; y < 318; y++) {
                if (canvas.rgbAt(32 + column * 96 + x, y) == Canvas.WHITE) {
                    white++;
                }
            }
        }
        return white;
    }

    @Test
    void силуэтУчитываетПрозрачностьИОтражениеОбоихФорматов() {
        for (Assets.Sprite s : List.of(new Assets.Sprite(new byte[]{10, 0}, null, 2, 1),
                Assets.Sprite.rgb(new int[]{0, 0xff000000}, 2, 1))) {
            canvas.clear(Canvas.GREEN);
            canvas.blitSilhouette(s, 0, 0, true, 1);
            assertEquals(Canvas.CYAN, canvas.rgbAt(0, 0));
            assertEquals(Canvas.GREEN, canvas.rgbAt(1, 0));
            canvas.blitSilhouette(s, 0, 0, false, 15);
            assertEquals(Canvas.CYAN, canvas.rgbAt(0, 0));
            assertEquals(Canvas.WHITE, canvas.rgbAt(1, 0));
        }
    }
}
