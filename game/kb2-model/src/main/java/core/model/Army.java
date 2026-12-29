package core.model;

import java.util.ArrayList;
import java.util.List;

/** Армия героя: слоты 0–4 боевые, 5–9 резерв. Пустой слот — {@code null}. */
public final class Army {
    public static final int FRONT = 5;
    public static final int SIZE = 10;

    public record Stack(int type, int count) {
    }

    private final Stack[] slots = new Stack[SIZE];

    public Stack get(int i) {
        return slots[i];
    }

    public void set(int i, Stack s) {
        slots[i] = s == null || s.count() <= 0 ? null : s;
    }

    public List<Stack> stacks() {
        List<Stack> out = new ArrayList<>();
        for (Stack s : slots) {
            if (s != null) {
                out.add(s);
            }
        }
        return out;
    }

    public boolean isEmpty() {
        return stacks().isEmpty();
    }

    public int countOf(int type) {
        return stacks().stream().filter(s -> s.type() == type).mapToInt(Stack::count).sum();
    }

    /** Добавляет воинов в стек того же типа или в первый свободный слот. */
    public boolean add(int type, int count) {
        for (int i = 0; i < SIZE; i++) {
            if (slots[i] != null && slots[i].type() == type) {
                slots[i] = new Stack(type, slots[i].count() + count);
                return true;
            }
        }
        for (int i = 0; i < SIZE; i++) {
            if (slots[i] == null) {
                set(i, new Stack(type, count));
                return true;
            }
        }
        return false;
    }

    /** Первое свободное место напротив выбранного отряда, в резерве или в расчёте. */
    public int firstFreeOpposite(int slot) {
        int start = slot < FRONT ? FRONT : 0;
        int end = slot < FRONT ? SIZE : FRONT;
        for (int i = start; i < end; i++) {
            if (slots[i] == null) {
                return i;
            }
        }
        return -1;
    }

    public void swap(int a, int b) {
        Stack t = slots[a];
        slots[a] = slots[b];
        slots[b] = t;
    }

    public long totalHp(TroopCatalog troops) {
        return stacks().stream().mapToLong(s -> (long) s.count() * troops.get(s.type()).hp()).sum();
    }

    /** Недельное содержание, {@code count·cost div 20} на слот (FUN_1000_333b). */
    public static long upkeep(Stack s, TroopCatalog troops) {
        TroopType t = troops.get(s.type());
        return t.has(Ability.MURLANT) ? 0 : slotExpense(s, t.cost());
    }

    private static long slotExpense(Stack stack, int cost) {
        return (long) stack.count() * cost / 20;
    }

    /** FUN_1000_20f7 считает все слоты, даже у бесплатных МУРЛАНТОВ читает слово cost целиком. */
    public long statusExpenses(TroopCatalog troops) {
        long total = 0;
        for (Stack stack : slots) {
            if (stack == null) {
                continue;
            }
            TroopType t = troops.get(stack.type());
            int cost = t.has(Ability.MURLANT) ? (t.bodyType() << 8) | t.lifeWeeks() : t.cost();
            total += slotExpense(stack, cost);
        }
        return total;
    }
}
