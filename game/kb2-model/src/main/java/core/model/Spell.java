package core.model;

/** Заклинания; порядковый номер совпадает с индексом счётчика DS:D158. */
public enum Spell {
    TIME_STOP("ОСТАНОВКА ВРЕМЕНИ"), STAND_STILL("СМИРНО!"), TO_CASTLE("ПЕРЕХОД К ЗАМКУ"),
    TO_TOWN("ПЕРЕХОД К ГОРОДУ"), GIVE_ARMY("ДАТЬ АРМИЮ"), QUASI_AUTHORITY("КВАЗИ АВТОРИТЕТ"),
    GIVE_MAGIC("ДАТЬ ВОЛШЕБСТВО"), TELEPORT("ТЕЛЕПОРТ"), CLONE("РАЗМНОЖЕНИЕ"), LIGHTNING("ШАРОВАЯ МОЛНИЯ"),
    FREEZE("МОРОЗ"), CLUB("ДУБИНКА"), RESURRECT("ВОСКРЕШЕНИЕ"), INFECTION("ИНФЕКЦИЯ");

    public final String title;

    Spell(String title) {
        this.title = title;
    }

    public boolean isBattle() {
        return ordinal() >= TELEPORT.ordinal();
    }

    public boolean onOwnStack() {
        return this == TELEPORT || this == CLONE || this == RESURRECT;
    }
}
