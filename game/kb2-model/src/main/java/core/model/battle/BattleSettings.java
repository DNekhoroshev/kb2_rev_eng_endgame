package core.model.battle;

/** Параметры героя и мира, влияющие на бой. */
public record BattleSettings(long command, int damageBonus, int troopOfWeek, int magicPower) {
}
