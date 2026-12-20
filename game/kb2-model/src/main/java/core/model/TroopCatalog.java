package core.model;

import java.util.Collection;
import java.util.Map;
import java.util.TreeMap;

/** Все известные типы войск: 25 оригинальных, МУРЛАНТЫ из сейва и отряды Мальгримии. */
public final class TroopCatalog {
    private final Map<Integer, TroopType> types = new TreeMap<>();

    public TroopCatalog(Collection<TroopType> initial) {
        putAll(initial);
    }

    public void put(TroopType t) {
        types.put(t.id(), t);
    }

    public void putAll(Collection<TroopType> all) {
        all.forEach(this::put);
    }

    public TroopType get(int id) {
        TroopType t = types.get(id);
        if (t == null) {
            throw new IllegalArgumentException("Неизвестный тип войск: " + id);
        }
        return t;
    }

    public Collection<TroopType> all() {
        return types.values();
    }
}
