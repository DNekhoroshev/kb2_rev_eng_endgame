package core.view;

import com.badlogic.gdx.Input.Keys;
import core.model.Army;
import core.model.Spell;
import core.model.SpellBook;
import core.model.TroopCatalog;
import core.model.TroopType;
import core.model.battle.Battle;
import core.model.battle.BattleSettings;
import core.model.battle.BattleStack;
import org.junit.jupiter.api.Test;

import java.util.List;
import java.util.Set;

import static core.view.BattleController.Mode.*;
import static org.junit.jupiter.api.Assertions.*;

class BattleControllerTest {
    private final SpellBook book = new SpellBook();
    private final BattleController ui = setup();
    private final Battle b = ui.battle;

    private BattleController setup() {
        TroopType archer = new TroopType(5, "Лучники", 10, 2, false, 1, 1, 100, 3, 0, 0, Set.of());
        TroopType flyer = new TroopType(1, "Лешие", 10, 2, true, 1, 0, 100, 3, 0, 0, Set.of());
        Army army = new Army();
        army.set(0, new Army.Stack(5, 20));
        army.set(1, new Army.Stack(1, 20));
        Battle battle = new Battle(army, new TroopCatalog(List.of(archer, flyer)),
                List.of(new Battle.Enemy(archer, 20)), new BattleSettings(5000, 0, 99, 1),
                book, List.of(), n -> n == 30 ? 15 : 0);
        battle.start();
        return new BattleController(battle);
    }

    private void keys(int... sequence) {
        for (int key : sequence) {
            ui.poll(k -> k == key);
        }
    }

    @Test
    void стрелкиДвигаютРамкуДоКомандыМ() {
        BattleStack archer = b.current();
        keys(Keys.LEFT, Keys.UP, Keys.RIGHT, Keys.M);
        assertEquals(SELECT, ui.mode);
        assertEquals(1, ui.x);
        assertEquals(0, archer.x);
        keys(Keys.LEFT, Keys.M, Keys.NUMPAD_3);
        assertEquals(MOVE, ui.mode);
        assertSame(archer, b.at(1, 1));
        keys(Keys.ESCAPE);
        assertEquals(SELECT, ui.mode);
        assertEquals(1, archer.movesLeft);
        keys(Keys.M, Keys.RIGHT);
        assertTrue(archer.acted);
        assertEquals(SELECT, ui.mode);
        assertSame(b.current(), b.at(ui.x, ui.y));
        assertEquals(0, b.enemyTurns());
    }

    @Test
    void пробелПропускаетОтрядАЕЗавершаетХод() {
        keys(Keys.SPACE);
        assertTrue(b.heroes().getFirst().acted);
        assertEquals(0, b.enemyTurns());
        keys(Keys.UP, Keys.M);
        assertEquals(SELECT, ui.mode);
        keys(Keys.E);
        assertEquals(1, b.enemyTurns());
        keys(Keys.E);
        assertEquals(2, b.enemyTurns());
    }

    @Test
    void выстрелТолькоПоВрагуИПриНаличииСтрел() {
        BattleStack archer = b.current();
        keys(Keys.F);
        assertEquals(SELECT, ui.mode);
        keys(Keys.S, Keys.LEFT, Keys.ENTER);
        assertEquals(SHOOT, ui.mode);
        keys(Keys.ESCAPE);
        assertEquals(1, archer.shots);
        keys(Keys.S, Keys.ENTER);
        assertTrue(b.enemies().getFirst().pool < 2000);
        assertEquals(0, archer.shots);
        keys(Keys.E, Keys.S);
        assertEquals(SELECT, ui.mode);
        assertFalse(ui.message.isEmpty());
    }

    @Test
    void полётТолькоОдинРазИПослеНегоДоступенУдар() {
        keys(Keys.TAB, Keys.S);
        assertEquals(SELECT, ui.mode);
        keys(Keys.F, Keys.ENTER);
        assertEquals(FLY, ui.mode);
        keys(Keys.NUMPAD_3, Keys.NUMPAD_3, Keys.NUMPAD_3, Keys.RIGHT, Keys.ENTER);
        assertSame(b.current(), b.at(4, 4));
        assertEquals(2, b.current().movesLeft);
        keys(Keys.F);
        assertEquals(SELECT, ui.mode);
        keys(Keys.M, Keys.RIGHT);
        assertTrue(b.enemies().getFirst().pool < 2000);
        assertTrue(b.heroes().getLast().acted);
    }

    @Test
    void магияФильтруетКнигуИПроверяетСторонуЦели() {
        book.setCount(Spell.TIME_STOP, 1);
        keys(Keys.U);
        assertEquals(SELECT, ui.mode);
        book.setCount(Spell.TELEPORT, 1);
        book.setCount(Spell.LIGHTNING, 1);
        keys(Keys.U);
        assertEquals(SPELL_MENU, ui.mode);
        assertEquals(List.of(Spell.TELEPORT, Spell.LIGHTNING), ui.spells);
        keys(Keys.DOWN, Keys.ENTER);
        assertEquals(SPELL_TARGET, ui.mode);
        keys(Keys.NUMPAD_7, Keys.NUMPAD_7, Keys.NUMPAD_7, Keys.NUMPAD_7, Keys.LEFT, Keys.ENTER);
        assertEquals(SPELL_TARGET, ui.mode);
        assertEquals(1, book.count(Spell.LIGHTNING));
        keys(Keys.ESCAPE, Keys.U, Keys.DOWN, Keys.ENTER, Keys.ENTER);
        assertEquals(0, book.count(Spell.LIGHTNING));
        assertEquals(1920, b.enemies().getFirst().pool);
        keys(Keys.U);
        assertEquals(SELECT, ui.mode);
    }

    @Test
    void телепортМожноОтменитьДоВыбораСвободнойКлетки() {
        book.setCount(Spell.TELEPORT, 1);
        keys(Keys.U, Keys.ENTER, Keys.ENTER, Keys.DOWN, Keys.ENTER);
        assertEquals(TELEPORT_DESTINATION, ui.mode);
        keys(Keys.ESCAPE);
        assertEquals(1, book.count(Spell.TELEPORT));
        keys(Keys.U, Keys.ENTER, Keys.ENTER, Keys.RIGHT, Keys.ENTER);
        assertEquals(SELECT, ui.mode);
        assertEquals(0, book.count(Spell.TELEPORT));
        assertSame(b.current(), b.at(1, 0));
    }

    @Test
    void бегствоТребуетПодтверждения() {
        keys(Keys.F10, Keys.ESCAPE);
        assertFalse(b.over());
        keys(Keys.F10, Keys.ENTER);
        assertEquals(Battle.State.LOST, b.state());
    }

    @Test
    void рамкаМигаетИМеняетЦветАПротивникОтражён() {
        Assets assets = new Assets();
        Canvas c = new Canvas(assets.font());
        BattleRenderer.draw(c, assets, ui, false);
        byte[] sprite = assets.troopSprite(5).indexed();
        for (int y = 0; y < 50; y++) {
            for (int x = 0; x < 96; x++) {
                int pixel = sprite[y * 96 + x];
                if (pixel != Canvas.TRANSPARENT) {
                    assertEquals(Canvas.EGA[pixel], c.rgbAt(32 + x, 18 + y));
                    assertEquals(Canvas.EGA[pixel], c.rgbAt(607 - x, 258 + y));
                }
            }
        }
        assertNotEquals(Canvas.BLACK, c.rgbAt(32, 18));
        BattleRenderer.draw(c, assets, ui, true);
        assertEquals(Canvas.BLACK, c.rgbAt(32, 18));
        keys(Keys.M);
        BattleRenderer.draw(c, assets, ui, true);
        assertEquals(Canvas.YELLOW, c.rgbAt(32, 18));
        keys(Keys.ESCAPE, Keys.S);
        BattleRenderer.draw(c, assets, ui, true);
        assertEquals(Canvas.RED, c.rgbAt(512, 258));
        keys(Keys.ESCAPE, Keys.TAB, Keys.F);
        BattleRenderer.draw(c, assets, ui, true);
        assertEquals(Canvas.WHITE, c.rgbAt(32, 78));
    }
}
