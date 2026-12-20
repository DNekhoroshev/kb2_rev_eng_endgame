package core.campaign.malgrimia;

import core.legacy.ImportedGame;

import java.util.ArrayList;
import java.util.List;

/** Условие перехода на Мальгримию (FUN_1000_28a4): все части карты и сложность «Игра». */
public final class EntryGate {
    private EntryGate() {
    }

    /** @return причины, по которым настоящий поход невозможен; пусто — можно плыть. */
    public static List<String> missing(ImportedGame g) {
        List<String> out = new ArrayList<>();
        if (!g.ancientMap().complete()) {
            out.add("частей древней карты " + g.ancientMap().parts() + " из 5");
        }
        if (g.difficulty() != ImportedGame.DIFFICULTY_GAME) {
            out.add("нужна сложность \"Игра\"");
        }
        return out;
    }
}
