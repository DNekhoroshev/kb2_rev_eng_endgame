package core.campaign.malgrimia;

import core.model.battle.Battle;
import core.model.battle.BattleRule;
import core.model.battle.BattleStack;

/** Прилив Ундина: каждый пятый ход врага отряды героя теряют 10 % здоровья. */
public final class UndinRule implements BattleRule {
    public static final int UNDIN = 40;
    public static final int PERIOD = 5;

    private static boolean alive(Battle b) {
        return b.enemies().stream().anyMatch(s -> s.type.id() == UNDIN && s.alive());
    }

    @Override
    public void beforeHeroTurn(Battle b) {
        if (alive(b) && (b.enemyTurns() + 1) % PERIOD == 0) {
            b.message("Вода прибывает! Близится Прилив.");
        }
    }

    @Override
    public void beforeEnemyTurn(Battle b) {
        if (!alive(b) || b.enemyTurns() % PERIOD != 0) {
            return;
        }
        b.message("ПРИЛИВ!");
        for (BattleStack s : b.heroes()) {
            if (s.alive()) {
                s.pool -= s.pool / 10;
                s.count = (int) Math.min(s.count, s.fighters());
            }
        }
    }
}
