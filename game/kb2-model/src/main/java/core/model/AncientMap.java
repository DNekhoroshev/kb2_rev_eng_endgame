package core.model;

/** Прогресс сбора древней карты: по одной части на континент. */
public record AncientMap(int parts, boolean[] metHosts, boolean[] takenParts) {
    public static final int TOTAL = 5;

    public boolean complete() {
        return parts >= TOTAL;
    }
}
