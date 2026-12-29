package core.model.battle;

import core.model.Army;
import core.model.Rng;
import core.model.Spell;
import core.model.SpellBook;
import core.model.TroopCatalog;
import core.model.TroopType;
import org.junit.jupiter.api.Test;

import java.util.EnumSet;
import java.util.List;
import java.util.Set;

import static org.junit.jupiter.api.Assertions.*;

class BattleFieldTest {
    private static final TroopType HERO = type(1, true, 0);
    private static final TroopType ENEMY = type(2, false, 0);
    // Единственное препятствие в (1, 0), первым ходит герой.
    private static final Rng FOREST = n -> n == 30 ? 15 : n == 6 ? 1 : 0;

    private static TroopType type(int id, boolean flying, int shots) {
        return new TroopType(id, "Отряд", 20, 2, flying, 1, shots, 100, 12, 0, 0, Set.of());
    }

    private static Battle battle(Rng rng, TroopType enemy, int count, SpellBook book, int... slots) {
        Army army = new Army();
        for (int slot : slots) {
            army.set(slot, new Army.Stack(HERO.id(), 10));
        }
        Battle b = new Battle(army, new TroopCatalog(List.of(HERO, enemy)),
                List.of(new Battle.Enemy(enemy, count)), new BattleSettings(5000, 0, 99, 1),
                book, List.of(), rng);
        b.start();
        return b;
    }

    @Test
    void поляСвязныИСтартовыеКолонкиСвободны() {
        var types = EnumSet.noneOf(BattleField.Terrain.class);
        for (int seed = 0; seed < 500; seed++) {
            BattleField field = new BattleField(Rng.seeded(seed));
            int obstacles = 0;
            boolean[][] reached = new boolean[Battle.COLS][Battle.ROWS];
            reached[0][0] = true;
            for (int x = 0; x < Battle.COLS; x++) {
                for (int y = 0; y < Battle.ROWS; y++) {
                    types.add(field.at(x, y));
                    if (!field.passable(x, y)) {
                        assertTrue(x > 0 && x < Battle.COLS - 1);
                        obstacles++;
                    }
                }
            }
            assertEquals(Rng.seeded(seed).random(6), obstacles);
            int grass = 1;
            boolean changed;
            do {
                changed = false;
                for (int x = 0; x < Battle.COLS; x++) {
                    for (int y = 0; y < Battle.ROWS; y++) {
                        if (!reached[x][y]) {
                            continue;
                        }
                        for (int i = x - 1; i <= x + 1; i++) {
                            for (int j = y - 1; j <= y + 1; j++) {
                                if (field.passable(i, j) && !reached[i][j]) {
                                    reached[i][j] = true;
                                    grass++;
                                    changed = true;
                                }
                            }
                        }
                    }
                }
            } while (changed);
            assertEquals(Battle.COLS * Battle.ROWS, grass + obstacles);
        }
        assertEquals(EnumSet.allOf(BattleField.Terrain.class), types);
    }

    @Test
    void инициативаМеняетсяМежду14И15() {
        for (int roll : List.of(0, 14, 15, 29)) {
            Battle b = battle(n -> n == 30 ? roll : 0, ENEMY, 1, new SpellBook(), 0);
            assertEquals(roll < 15 ? 1 : 0, b.enemyTurns());
            assertEquals(Battle.State.HERO_TURN, b.state());
        }
    }

    @Test
    void поражениеОтПервогоВыстрелаВрага() {
        Battle b = battle(n -> 0, type(2, false, 1), 1000, new SpellBook(), 0);
        assertEquals(Battle.State.LOST, b.state());
        assertNull(b.current());
    }

    @Test
    void победаОтветнымУдаромПриПервомХодеВрага() {
        Battle b = battle(n -> 0, type(2, true, 0).withStats(10, 12), 1, new SpellBook(), 0);
        assertEquals(Battle.State.WON, b.state());
        assertEquals(1, b.enemyTurns());
        assertNull(b.current());
    }

    @Test
    void отрядыРасставляютсяОтПротивоположныхУгловБезПропусков() {
        Battle b = battle(FOREST, ENEMY, 10, new SpellBook(), 1, 4);
        assertEquals(1, b.at(0, 0).slot);
        assertEquals(4, b.at(0, 1).slot);
        assertSame(b.enemies().getFirst(), b.at(5, 4));
    }

    @Test
    void нельзяВойтиИлиПриземлитьсяВЛесуИНаЗанятойКлетке() {
        SpellBook book = new SpellBook();
        book.setCount(Spell.TELEPORT, 1);
        Battle b = battle(FOREST, ENEMY, 10, book, 0, 1);
        BattleStack hero = b.current();
        assertEquals(BattleField.Terrain.FOREST, b.field().at(1, 0));
        assertFalse(b.move(-1, 0));
        assertFalse(b.move(1, 0));
        assertFalse(b.move(0, 1));
        assertFalse(b.fly(1, 0));
        assertFalse(b.fly(0, 1));
        assertFalse(b.fly(5, 4));
        assertFalse(b.cast(Spell.TELEPORT, hero, 1, 0));
        assertFalse(b.cast(Spell.TELEPORT, hero, 5, 4));
        assertFalse(hero.flew);
        assertEquals(2, hero.movesLeft);
        assertEquals(1, book.count(Spell.TELEPORT));
        assertTrue(b.cast(Spell.TELEPORT, hero, 2, 0));
        assertEquals(0, book.count(Spell.TELEPORT));
    }

    @Test
    void перелётСохраняетШагиИВозможностьУдара() {
        Battle b = battle(FOREST, ENEMY, 10, new SpellBook(), 0, 1);
        BattleStack hero = b.current();
        assertTrue(b.move(1, 1));
        assertTrue(b.fly(4, 4));
        assertEquals(1, hero.movesLeft);
        assertFalse(b.fly(4, 3));
        assertSame(hero, b.current());
        BattleStack enemy = b.at(5, 4);
        long hp = enemy.pool;
        assertTrue(b.move(1, 0));
        assertTrue(enemy.pool < hp);
        assertTrue(hero.acted);
        assertFalse(b.select(hero));
        assertFalse(b.select(null));
        assertFalse(b.select(enemy));
        assertEquals(0, b.enemyTurns());
        b.endHeroTurn();
        assertEquals(1, b.enemyTurns());
        assertTrue(b.fly(2, 0));
    }

    @Test
    void врагОбходитЛесИДоходитДоЦели() {
        Battle b = battle(FOREST, ENEMY, 10, new SpellBook(), 0);
        BattleStack hero = b.current();
        for (int i = 0; i < 5 && hero.pool == 1000; i++) {
            b.endHeroTurn();
            assertNull(b.at(1, 0));
        }
        assertTrue(hero.pool < 1000);
    }

    @Test
    void резервЖдётОсвобожденияЛевойКолонки() {
        Battle b = battle(FOREST, ENEMY, 10, new SpellBook(), 0, 1, 2, 3, 5);
        BattleStack enemy = b.enemies().getFirst();
        enemy.x = 0;
        assertFalse(b.deployReserve());
        assertEquals(1, b.reserve().size());
        enemy.x = 5;
        assertTrue(b.deployReserve());
        assertTrue(b.at(0, 4).acted);
    }
}
