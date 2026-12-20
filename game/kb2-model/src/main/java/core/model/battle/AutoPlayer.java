package core.model.battle;

import java.util.Comparator;

/** Простой автобой за героя — для тестов и отладочных снимков, в игре не используется. */
public final class AutoPlayer {
    private AutoPlayer() {
    }

    public static void playOut(Battle battle, int maxOrders) {
        for (int i = 0; i < maxOrders && !battle.over(); i++) {
            order(battle);
        }
    }

    public static void order(Battle battle) {
        battle.deployReserve();
        BattleStack me = battle.current();
        BattleStack target = battle.enemies().stream().filter(BattleStack::alive)
                .max(Comparator.comparingLong(BattleStack::power)).orElseThrow();
        if (battle.shoot(target)) {
            return;
        }
        for (BattleStack e : battle.enemies()) {
            if (e.alive() && me.adjacent(e) && battle.move(e.x - me.x, e.y - me.y)) {
                return;
            }
        }
        if (me.type.flying()) {
            for (int[] c : battle.freeAround(target.x, target.y)) {
                if (battle.fly(c[0], c[1])) {
                    return;
                }
            }
        }
        if (!battle.move(Integer.signum(target.x - me.x), Integer.signum(target.y - me.y))) {
            battle.pass();
        }
    }
}
