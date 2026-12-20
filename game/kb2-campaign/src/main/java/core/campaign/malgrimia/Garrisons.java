package core.campaign.malgrimia;

import core.model.TroopCatalog;
import core.model.TroopType;

import java.util.ArrayList;
import java.util.List;

/** Сборка отрядов врага по долям A0 из garrisons.json. */
public final class Garrisons {
    private Garrisons() {
    }

    /**
     * Численность отряда: {@code max(1, доля · A0 div hp)}. Ундин всегда один, но с HP и ударом,
     * зависящими от масштаба (см. {@link UndinBoss}).
     */
    public static List<core.model.battle.Battle.Enemy> build(Content content, String garrisonId, long scale,
                                                              TroopCatalog catalog) {
        Content.Garrison g = content.balance().garrisons().get(garrisonId);
        if (g == null) {
            throw new IllegalArgumentException("Нет гарнизона " + garrisonId);
        }
        List<core.model.battle.Battle.Enemy> out = new ArrayList<>();
        for (double[] pair : g.troops()) {
            int typeId = (int) pair[0];
            double share = pair[1];
            TroopType type = catalog.get(typeId);
            if (typeId == UndinBoss.UNDIN) {
                out.add(new core.model.battle.Battle.Enemy(UndinBoss.scaledType(type, content.balance(), scale), 1));
            } else {
                long hpBudget = (long) (share * scale);
                int count = (int) Math.max(1, hpBudget / type.hp());
                out.add(new core.model.battle.Battle.Enemy(type, count));
            }
        }
        return out;
    }

    /** Название гарнизона из garrisons.json (у крепостей в map.json своего title нет). */
    public static String title(Content content, String garrisonId) {
        Content.Garrison g = content.balance().garrisons().get(garrisonId);
        return g != null && g.title() != null ? g.title() : garrisonId;
    }

    /** Оценка суммарного HP гарнизона — для подсказок интерфейса. */
    public static long totalHp(Content content, String garrisonId, long scale, TroopCatalog catalog) {
        long sum = 0;
        for (core.model.battle.Battle.Enemy e : build(content, garrisonId, scale, catalog)) {
            sum += (long) e.count() * e.type().hp();
        }
        return sum;
    }
}
