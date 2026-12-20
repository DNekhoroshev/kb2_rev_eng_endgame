package core.campaign.malgrimia;

import java.util.Collection;
import java.util.List;

/** Три Печати Тёмного замка, выдаваемые за взятие крепостей G2–G4. */
public final class Seals {
    public static final String BONE = "bone";
    public static final String FOREST = "forest";
    public static final String STONE = "stone";
    public static final List<String> ALL = List.of(BONE, FOREST, STONE);
    public static final String GATE = "G";

    private Seals() {
    }

    public static String title(String id) {
        return switch (id) {
            case BONE -> "Печать Кости";
            case FOREST -> "Печать Леса";
            case STONE -> "Печать Камня";
            default -> id;
        };
    }

    public static boolean complete(Collection<String> seals) {
        return seals.containsAll(ALL);
    }
}
