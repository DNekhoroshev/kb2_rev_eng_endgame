package core.legacy;

import core.model.AncientMap;
import core.model.Hero;
import core.model.TroopType;

import java.util.List;

/**
 * Всё, что переносится из сейва оригинала.
 *
 * @param difficulty   байт DS:70E9: 3 — «Игра», 4…6 — тренировки
 * @param legacyWeeks  остаток недель оригинала (в кампании не используется)
 */
public record ImportedGame(Hero hero, AncientMap ancientMap, int difficulty, int[] hostState, int openedContinents,
                           int legacyWeeks, int troopOfWeek, List<TroopType> murlants, LegacySave save) {
    public static final int DIFFICULTY_GAME = 3;
}
