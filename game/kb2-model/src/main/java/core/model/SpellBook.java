package core.model;

public final class SpellBook {
    private final int[] counts = new int[Spell.values().length];
    private int capacity;

    public int count(Spell s) {
        return counts[s.ordinal()];
    }

    public void setCount(Spell s, int n) {
        counts[s.ordinal()] = Math.max(0, n);
    }

    public boolean use(Spell s) {
        if (counts[s.ordinal()] == 0) {
            return false;
        }
        counts[s.ordinal()]--;
        return true;
    }

    public int capacity() {
        return capacity;
    }

    public void setCapacity(int capacity) {
        this.capacity = capacity;
    }
}
