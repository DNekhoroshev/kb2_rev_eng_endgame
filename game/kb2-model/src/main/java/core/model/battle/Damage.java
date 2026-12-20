package core.model.battle;

import core.model.Ability;
import core.model.Rng;

/** Формулы урона оригинала: FUN_1ece_1fc8 (расчёт) и FUN_1ece_1eb4 (применение). */
public final class Damage {
    private Damage() {
    }

    /**
     * Урон с особенностями атакующего. ПРИЗРАКИ и ВАМПИРЫ здесь же пополняют свой пул — в оригинале это
     * происходит до проверки неуязвимости защитника.
     */
    public static long roll(BattleStack att, BattleStack def, int damageBonus, int troopOfWeek, Rng rng) {
        long n = att.fighters();
        long base = n * att.type.attack();
        long dmg = att.type.id() == troopOfWeek ? base + damageBonus
                : base / 3 + rng.random(2 * base / 3) + damageBonus;

        if (att.type.has(Ability.GROWS_BY_KILLS)) {
            att.pool += dmg;
            att.count = (int) Math.min(att.fighters(), 0xFFFF);
        }
        if (att.type.has(Ability.POISON) && !def.type.has(Ability.POISON_IMMUNE)) {
            dmg = Math.max(dmg, n * def.type.hp());
        }
        if (att.type.has(Ability.VAMPIRIC) && !def.type.has(Ability.VAMPIRE_IMMUNE)) {
            long healed = att.pool + dmg;
            att.pool = healed / att.type.hp() > att.initialCount ? (long) att.initialCount * att.type.hp() : healed;
            att.count = (int) att.fighters();
        }
        if (att.type.has(Ability.MIN_ONE_KILL) && !def.type.has(Ability.MIN_KILL_IMMUNE)) {
            dmg = Math.max(dmg, def.type.hp());
        }
        if (att.type.has(Ability.ALWAYS_MAX)) {
            dmg = base;
        }
        if (att.type.has(Ability.HALVING) && rng.random(10) > 5) {
            dmg = Math.max(dmg, def.pool / 2);
        }
        if (att.type.has(Ability.TRIPLE_DAMAGE)) {
            dmg *= 3;
        }
        return dmg;
    }

    /**
     * Применяет урон и возвращает число убитых по счётчику оригинала. Счёт намеренно расходится с
     * {@code ceil(H/hp)} так же, как в оригинале.
     */
    public static int apply(BattleStack def, long dmg) {
        if (dmg >= def.pool) {
            int killed = def.count;
            def.pool = 0;
            def.count = 0;
            return killed;
        }
        long hp = def.type.hp();
        long after = def.pool - dmg;
        long killed = def.pool / hp - after / hp;
        if (def.pool % hp == 0 && killed > 0 && after % hp > 0) {
            killed--;
        }
        def.pool = after;
        if (killed >= def.count) {
            int all = def.count;
            def.count = 0;
            def.pool = 0;
            return all;
        }
        def.count -= (int) killed;
        return (int) killed;
    }
}
