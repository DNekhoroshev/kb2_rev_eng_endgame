package core.model.battle;

/** Особые правила конкретного боя (например, механики Ундина). */
public interface BattleRule {
    default void beforeHeroTurn(Battle battle) {
    }

    default void beforeEnemyTurn(Battle battle) {
    }
}
