package core.campaign.malgrimia;

import core.model.TroopType;

/** Тёмный замок: три боя подряд, третий — с Ундином. */
public final class UndinBoss {
    public static final int UNDIN = 40;
    public static final String[] STAGES = {"T1", "T2", "T3"};
    public static final int STAGE_COUNT = STAGES.length;

    private UndinBoss() {
    }

    public static String stageId(int stage) {
        if (stage < 0 || stage >= STAGE_COUNT) {
            throw new IllegalArgumentException("Нет этапа Тёмного замка " + stage);
        }
        return STAGES[stage];
    }

    public static boolean hasUndin(Content content, String garrisonId) {
        Content.Garrison g = content.balance().garrisons().get(garrisonId);
        return g != null && g.undin();
    }

    /** Ундин: HP = 1,8·A0, удар = 0,45·A0; водяной щит и иммунитеты заданы в troops.json. */
    public static TroopType scaledType(TroopType base, Content.Balance balance, long scale) {
        int hp = Math.max(1, (int) (balance.bossHpShare() * scale));
        int attack = Math.max(1, (int) (balance.bossAttackShare() * scale));
        return base.withStats(hp, attack);
    }
}
