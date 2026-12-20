package core.campaign.malgrimia;

import core.model.Army;
import core.model.Rng;
import core.model.Spell;
import core.model.SpellBook;
import core.model.TroopCatalog;
import core.model.TroopType;
import core.model.battle.Battle;
import core.model.battle.BattleRule;
import core.model.battle.BattleSettings;
import core.model.battle.BattleStack;
import core.model.battle.Damage;
import org.junit.jupiter.api.Test;

import java.io.IOException;
import java.util.List;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertTrue;

class UndinBossTest {
    private static final Rng HERO_FIRST = n -> (int) (n / 2);
    private static final long HUGE_COMMAND = 1_000_000_000L;

    private static TroopCatalog catalog() throws IOException {
        Content c = Content.load();
        return TestSupport.catalog(c, TestSupport.dima());
    }

    private static TroopType undin(TroopCatalog cat, int hp, int attack) {
        return cat.get(UndinBoss.UNDIN).withStats(hp, attack);
    }

    private static Battle battle(TroopCatalog cat, int heroType, int heroCount, List<TroopType> foes,
                                 List<BattleRule> rules, int magicPower, SpellBook book) {
        Army army = new Army();
        army.set(0, new Army.Stack(heroType, heroCount));
        List<Battle.Enemy> enemies = foes.stream().map(t -> new Battle.Enemy(t, 1)).toList();
        return new Battle(army, cat, enemies,
                new BattleSettings(HUGE_COMMAND, 0, 99, magicPower), book, rules, HERO_FIRST);
    }

    @Test
    void waterShieldAbsorbsFirstHitButNotSpells() throws IOException {
        TroopCatalog cat = catalog();
        Battle b = battle(cat, 5, 2000, List.of(undin(cat, 1_000_000, 10)), List.of(new UndinRule()), 10,
                new SpellBook());
        b.start();
        BattleStack u = b.enemies().getFirst();
        long initial = u.pool;
        assertTrue(b.shoot(u), "первый выстрел по водяному щиту");
        assertEquals(initial, u.pool, "первое попадание не наносит урона");
        assertTrue(b.shoot(u), "второй выстрел");
        assertTrue(u.pool < initial, "после щита урон проходит");

        SpellBook book = new SpellBook();
        book.setCount(Spell.LIGHTNING, 1);
        Battle b2 = battle(cat, 5, 2000, List.of(undin(cat, 1_000_000, 10)), List.of(new UndinRule()), 10, book);
        b2.start();
        BattleStack u2 = b2.enemies().getFirst();
        assertTrue(b2.cast(Spell.LIGHTNING, u2, 0, 0));
        assertEquals(1_000_000 - 800, u2.pool, "ШАРОВАЯ МОЛНИЯ обходит водяной щит (80·P)");
    }

    @Test
    void lordOfWatersIsImmuneToInfectionPoisonAndKnightStrike() throws IOException {
        TroopCatalog cat = catalog();
        TroopType lord = undin(cat, 1_000_000, 10);

        SpellBook book = new SpellBook();
        book.setCount(Spell.INFECTION, 1);
        Battle b = battle(cat, 5, 2000, List.of(lord), List.of(new UndinRule()), 10, book);
        b.start();
        BattleStack u = b.enemies().getFirst();
        assertTrue(b.cast(Spell.INFECTION, u, 0, 0));
        assertEquals(0, u.infection, "ИНФЕКЦИЯ не действует на Ундина");
        assertEquals(10, u.type.attack());

        BattleStack target = new BattleStack(lord, 1, true, 0);
        BattleStack snakes = new BattleStack(cat.get(15), 1, false, 0); // ЗМЕИ, яд
        long poison = Damage.roll(snakes, target, 0, 99, HERO_FIRST);
        assertTrue(poison < lord.hp(), "яд ЗМЕЙ не превращается в гарантированное убийство");

        BattleStack knight = new BattleStack(cat.get(19), 1, false, 0); // РЫЦАРИ
        long strike = Damage.roll(knight, new BattleStack(lord, 1, true, 0), 0, 99, HERO_FIRST);
        assertTrue(strike < lord.hp(), "РЫЦАРИ не убивают Ундина одним ударом");
    }

    @Test
    void tideComesEveryFifthEnemyTurnWithWarningAndTenPercentLoss() throws IOException {
        TroopCatalog cat = catalog();
        TroopType idleUndin = undin(cat, 1_000_000, 0);
        Battle b = battle(cat, 0, 60_000, List.of(idleUndin), List.of(new UndinRule()), 0, new SpellBook());
        b.start();
        BattleStack hero = b.heroes().getFirst();
        long initial = hero.pool;
        for (int pass = 1; pass <= 4; pass++) {
            b.pass();
            assertEquals(initial, hero.pool, "до пятого хода врага Прилива нет");
        }
        assertTrue(b.log().stream().anyMatch(s -> s.contains("Вода прибывает")),
                "за ход до Прилива есть предупреждение");
        assertFalse(b.log().contains("ПРИЛИВ!"));
        b.pass();
        assertEquals(5, b.enemyTurns());
        assertTrue(b.log().contains("ПРИЛИВ!"));
        assertEquals(initial - initial / 10, hero.pool, "Прилив снимает 10% текущего HP");
        assertEquals(hero.fighters(), hero.count);
    }

    @Test
    void freezeSkipsUndinTurnButTideStillCounts() throws IOException {
        TroopCatalog cat = catalog();
        TroopType strongUndin = undin(cat, 1_000_000, 10_000);
        SpellBook book = new SpellBook();
        book.setCount(Spell.FREEZE, 10);
        Battle b = battle(cat, 0, 60_000, List.of(strongUndin), List.of(new UndinRule()), 1, book);
        b.start();
        BattleStack hero = b.heroes().getFirst();
        BattleStack u = b.enemies().getFirst();
        long initial = hero.pool;
        for (int turn = 1; turn <= 4; turn++) {
            assertTrue(b.cast(Spell.FREEZE, u, 0, 0), "МОРОЗ на " + turn + "-м ходу");
            b.pass();
            assertEquals(initial, hero.pool, "замороженный Ундин не бьёт");
        }
        long beforeFifth = hero.pool;
        assertTrue(b.cast(Spell.FREEZE, u, 0, 0));
        b.pass();
        assertTrue(b.log().contains("ПРИЛИВ!"), "отсчёт Прилива идёт и при заморозке");
        assertEquals(beforeFifth - beforeFifth / 10, hero.pool, "на пятом ходу Прилив срабатывает");
        assertTrue(b.log().stream().filter(s -> s.contains("заморожены")).count() >= 5);
    }
}
