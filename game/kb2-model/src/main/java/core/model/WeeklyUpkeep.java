package core.model;

import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

/** Недельный расчёт по FUN_1000_333b. Исходные армия и каталог не меняются. */
public final class WeeklyUpkeep {
    private WeeklyUpkeep() {
    }

    public enum Reason { DISBANDED, EXPIRED }

    public record Loss(int slot, Army.Stack stack, Reason reason, long compensation) {
    }

    public record Result(Army army, Map<Integer, Integer> lifeWeeks, long paid, long balance, List<Loss> losses) {
        public Result {
            lifeWeeks = Map.copyOf(lifeWeeks);
            losses = List.copyOf(losses);
        }

        public long compensation() {
            return losses.stream().mapToLong(Loss::compensation).sum();
        }
    }

    /** Золото передаётся уже с недельным доходом. */
    public static Result calculate(Army source, TroopCatalog troops, long gold) {
        Army army = new Army();
        for (int i = 0; i < Army.SIZE; i++) {
            army.set(i, source.get(i));
        }
        Map<Integer, Integer> life = new HashMap<>();
        List<Loss> losses = new ArrayList<>();
        long total;
        do {
            total = 0;
            long highest = 0;
            int candidate = -1;
            for (int i = 0; i < Army.SIZE; i++) {
                Army.Stack stack = army.get(i);
                if (stack == null) {
                    continue;
                }
                TroopType type = troops.get(stack.type());
                if (type.has(Ability.MURLANT)) {
                    // Общий срок типа меняется при каждом посещении слота, в том числе при пересчёте.
                    int weeks = life.getOrDefault(type.id(), type.lifeWeeks());
                    if (weeks == 1) {
                        army.set(i, null);
                        losses.add(new Loss(i, stack, Reason.EXPIRED, 0));
                    } else {
                        life.put(type.id(), (weeks - 1) & 0xff);
                    }
                    continue;
                }
                long cost = Army.upkeep(stack, troops);
                total += cost;
                if (cost > highest) {
                    highest = cost;
                    candidate = i;
                }
            }
            if (gold < total) {
                if (candidate < 0) {
                    throw new IllegalStateException("Отрицательный баланс без платных отрядов");
                }
                Army.Stack stack = army.get(candidate);
                long refund = (long) stack.count() * troops.get(stack.type()).cost() / 100;
                losses.add(new Loss(candidate, stack, Reason.DISBANDED, refund));
                army.set(candidate, null);
                gold += refund;
                total -= highest;
            }
            // При равенстве расчёт закончен, дополнительный проход состарил бы Мурлантов.
        } while (gold < total);
        return new Result(army, life, total, gold - total, losses);
    }
}
