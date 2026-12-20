package core.model.battle;

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Comparator;
import java.util.List;

/** ИИ врага (FUN_1ece_3a0b): цели — тот же тип / сильнейший стрелок, затем сильнейший стек. */
final class EnemyAi {
    private EnemyAi() {
    }

    static void act(Battle battle, BattleStack me) {
        List<BattleStack> targets = targets(battle, me);
        if (targets.isEmpty()) {
            return;
        }
        if (me.shots > 0) {
            me.shots--;
            battle.strike(me, targets.getFirst());
        } else if (me.type.flying()) {
            fly(battle, me, targets);
        } else {
            walk(battle, me, targets);
        }
    }

    static List<BattleStack> targets(Battle battle, BattleStack me) {
        Comparator<BattleStack> byPower = Comparator.comparingLong(BattleStack::power).reversed();
        List<BattleStack> alive = new ArrayList<>(battle.heroes().stream().filter(BattleStack::alive).toList());
        alive.sort(byPower);
        List<BattleStack> first = new ArrayList<>();
        alive.stream().filter(s -> s.type.id() == me.type.id()).findFirst().ifPresent(first::add);
        alive.stream().filter(s -> s.shots > 0 && !first.contains(s)).findFirst().ifPresent(first::add);
        first.sort(byPower);
        alive.removeAll(first);
        first.addAll(alive);
        return first;
    }

    private static void fly(Battle battle, BattleStack me, List<BattleStack> targets) {
        for (BattleStack t : targets) {
            if (me.adjacent(t)) {
                battle.melee(me, t);
                return;
            }
            List<int[]> cells = battle.freeAround(t.x, t.y);
            if (!cells.isEmpty()) {
                me.x = cells.getFirst()[0];
                me.y = cells.getFirst()[1];
                battle.melee(me, t);
                return;
            }
        }
    }

    /** Шаг стоит 1 ход, вход в клетку врага (атака) — тоже. */
    private static void walk(Battle battle, BattleStack me, List<BattleStack> targets) {
        for (int step = 0; step < me.type.moves(); step++) {
            for (BattleStack t : targets) {
                if (me.adjacent(t)) {
                    battle.melee(me, t);
                    return;
                }
            }
            int[] next = null;
            for (int i = 0; next == null && i < targets.size(); i++) {
                next = firstStep(battle, me, targets.get(i));
            }
            if (next == null) {
                return;
            }
            me.x = next[0];
            me.y = next[1];
        }
    }

    /** Первый шаг кратчайшего пути по свободным клеткам к соседству с целью. */
    private static int[] firstStep(Battle battle, BattleStack me, BattleStack target) {
        int[][] first = new int[Battle.COLS * Battle.ROWS][];
        ArrayDeque<int[]> queue = new ArrayDeque<>();
        queue.add(new int[]{me.x, me.y});
        while (!queue.isEmpty()) {
            int[] c = queue.poll();
            for (int[] n : battle.freeAround(c[0], c[1])) {
                int key = n[0] + n[1] * Battle.COLS;
                if (first[key] != null) {
                    continue;
                }
                int[] origin = first[c[0] + c[1] * Battle.COLS];
                first[key] = origin != null ? origin : n;
                if (Math.max(Math.abs(n[0] - target.x), Math.abs(n[1] - target.y)) == 1) {
                    return first[key];
                }
                queue.add(n);
            }
        }
        return null;
    }
}
