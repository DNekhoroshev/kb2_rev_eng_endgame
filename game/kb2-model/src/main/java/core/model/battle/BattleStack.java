package core.model.battle;

import core.model.TroopType;

/** Стек на поле боя (аналог TBattleStack): пул здоровья и счётчик воинов хранятся раздельно. */
public final class BattleStack {
    public final TroopType type;
    public final boolean enemy;
    public final int slot;
    public final int initialCount;
    public int count;
    public long pool;
    public int shots;
    public int retaliations;
    public int movesLeft;
    public int x = -1;
    public int y = -1;
    public boolean acted;
    public boolean flew;
    public boolean outOfControl;
    public boolean bound;
    public int infection;

    /** Положение и состояние отряда на момент события, до следующих действий ИИ. */
    public record Snapshot(TroopType type, boolean enemy, int x, int y, int count, boolean outOfControl, boolean bound) {
    }

    public Snapshot snapshot() {
        return new Snapshot(type, enemy, x, y, count, outOfControl, bound);
    }

    public BattleStack(TroopType type, int count, boolean enemy, int slot) {
        this.type = type;
        this.enemy = enemy;
        this.slot = slot;
        this.count = count;
        this.initialCount = count;
        this.pool = (long) count * type.hp();
        this.shots = type.shots();
        this.retaliations = type.retaliations();
    }

    public boolean alive() {
        return count > 0 && pool > 0;
    }

    /** Живые атакующие: {@code ceil(H / hp)}. */
    public long fighters() {
        return (pool + type.hp() - 1) / type.hp();
    }

    /** Суммарный удар стека — по нему ИИ выбирает цели. */
    public long power() {
        return (long) count * type.attack();
    }

    public boolean adjacent(BattleStack o) {
        return Math.max(Math.abs(x - o.x), Math.abs(y - o.y)) == 1;
    }
}
