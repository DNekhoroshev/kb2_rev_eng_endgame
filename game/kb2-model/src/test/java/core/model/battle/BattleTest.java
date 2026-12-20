package core.model.battle;

import core.model.Ability;
import core.model.Army;
import core.model.Rng;
import core.model.Spell;
import core.model.SpellBook;
import core.model.TroopCatalog;
import core.model.TroopType;
import org.junit.jupiter.api.Test;

import java.util.EnumSet;
import java.util.List;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertTrue;

class BattleTest {
    private static final Rng MIN = n -> 0;
    private static final Rng MAX = n -> (int) Math.max(0, (n & 0xFFFF) - 1);

    private static TroopType type(int id, int hp, int atk, int shield, Ability... a) {
        EnumSet<Ability> set = EnumSet.noneOf(Ability.class);
        set.addAll(List.of(a));
        return new TroopType(id, "T" + id, 1000, 1, false, 1, 0, hp, atk, shield, 0, set);
    }

    private static BattleStack stack(TroopType t, int n) {
        return new BattleStack(t, n, false, 0);
    }

    @Test
    void damageIsBetweenThirdAndFullPlusBonus() {
        BattleStack a = stack(type(1, 10, 30, 0), 10);
        BattleStack d = stack(type(2, 100, 1, 0), 100);
        assertEquals(100 + 5, Damage.roll(a, d, 5, 99, MIN));
        assertEquals(100 + 199 + 5, Damage.roll(a, d, 5, 99, MAX));
        assertEquals(300 + 5, Damage.roll(a, d, 5, 1, MIN), "войско недели бьёт с максимумом");
    }

    @Test
    void attackerSpecials() {
        BattleStack d = stack(type(2, 1000, 1, 0), 10);
        BattleStack knight = stack(type(3, 10, 3, 0, Ability.MIN_ONE_KILL), 1);
        assertEquals(1000, Damage.roll(knight, d, 0, 99, MIN), "рыцарь убивает минимум одного");
        BattleStack snake = stack(type(4, 10, 3, 0, Ability.POISON), 4);
        assertEquals(4000, Damage.roll(snake, d, 0, 99, MIN));
        BattleStack dragon = stack(type(5, 10, 30, 0, Ability.TRIPLE_DAMAGE), 10);
        assertEquals(300, Damage.roll(dragon, d, 0, 99, MIN));
        BattleStack dino = stack(type(6, 10, 30, 0, Ability.ALWAYS_MAX), 10);
        assertEquals(300, Damage.roll(dino, d, 500, 99, MIN), "динозавры без прибавки героя");
    }

    @Test
    void killCountKeepsOriginalQuirk() {
        BattleStack d = stack(type(2, 100, 1, 0), 10);
        assertEquals(1, Damage.apply(d, 150));
        assertEquals(9, d.count);
        assertEquals(850, d.pool);
        // H mod hp > 0, H' mod hp = 0: убитых на одного меньше, чем ceil(H/hp)
        assertEquals(0, Damage.apply(d, 50));
        assertEquals(9, d.count);
        assertEquals(800, d.pool);
        assertEquals(9, Damage.apply(d, 800));
        assertFalse(d.alive());
    }

    private static Battle battle(TroopType hero, int heroes, TroopType foe, int foes, long command, int magic,
                                 SpellBook book) {
        TroopCatalog cat = new TroopCatalog(List.of(hero, foe));
        Army army = new Army();
        army.set(0, new Army.Stack(hero.id(), heroes));
        return new Battle(army, cat, List.of(new Battle.Enemy(foe, foes)),
                new BattleSettings(command, 0, 99, magic), book, List.of(), MAX);
    }

    @Test
    void shieldAbsorbsFirstHits() {
        TroopType hero = type(1, 10, 100, 0);
        TroopType shielded = type(2, 1000, 1, 2);
        Battle b = battle(hero, 10, shielded, 5, 1000, 0, new SpellBook());
        b.start();
        BattleStack foe = b.enemies().getFirst();
        foe.retaliations = 0;
        b.strike(b.heroes().getFirst(), foe);
        b.strike(b.heroes().getFirst(), foe);
        long before = foe.pool;
        b.strike(b.heroes().getFirst(), foe);
        assertTrue(foe.pool < before);
    }

    @Test
    void resurrectionBugAndOneSpellPerTurn() {
        SpellBook book = new SpellBook();
        book.setCount(Spell.RESURRECT, 2);
        Battle b = battle(type(1, 100, 1, 0), 10, type(2, 100, 1, 0), 1, 100_000, 10, book);
        b.start();
        BattleStack own = b.heroes().getFirst();
        Damage.apply(own, 500);
        assertEquals(5, own.count);
        assertTrue(b.cast(Spell.RESURRECT, own, 0, 0));
        // (500 + 500) / 100 = 10 → 5 + 10 > 10 → стек восстановлен целиком, хотя 50P = только 5 воинов
        assertEquals(10, own.count);
        assertEquals(1000, own.pool);
        assertFalse(b.cast(Spell.RESURRECT, own, 0, 0), "одно заклинание за ход");
    }

    @Test
    void stackAboveCommandIsOutOfControlAndLeaves() {
        Battle b = battle(type(1, 100, 1, 0), 10, type(2, 100_000, 1, 0), 1, 500, 0, new SpellBook());
        b.start();
        assertTrue(b.heroes().getFirst().outOfControl);
        b.retreat();
        Army army = new Army();
        b.writeBack(army);
        assertTrue(army.isEmpty());
    }

    @Test
    void autoPlayerFinishesBattle() {
        Battle b = battle(type(1, 100, 80, 0), 50, type(2, 100, 20, 0), 20, 100_000, 0, new SpellBook());
        b.start();
        AutoPlayer.playOut(b, 500);
        assertEquals(Battle.State.WON, b.state());
        assertEquals(20 * 500, b.loot());
    }
}
