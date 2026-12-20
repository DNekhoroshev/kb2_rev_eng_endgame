package core.model;

/** Артефакты (тайлы 1A, 19, 18, 1B) и найденные заклинания ритуала. */
public final class Inventory {
    public static final int[] ARTIFACT_TILES = {0x1A, 0x19, 0x18, 0x1B};

    public final boolean[] artifacts = new boolean[4];
    public final boolean[] ritualSpells = new boolean[8];
}
