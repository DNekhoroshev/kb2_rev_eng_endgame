package core.model;

public final class Hero {
    public long gold;
    public long weeklyIncome;
    public long authority;
    public long tempAuthority;
    public int damageBonus;
    public int magicPower;
    public int mana;
    public int tornadoes;
    public boolean siegeEngine;
    public final Army army = new Army();
    public final SpellBook spells = new SpellBook();
    public final Workers workers = new Workers();
    public final Inventory inventory = new Inventory();

    /** Авторитет, по которому считается подчинение войск. */
    public long command() {
        return authority + tempAuthority;
    }

    /** Сколько воинов типа {@code t} слушается героя в одном стеке. */
    public long commandLimit(TroopType t) {
        return t.has(Ability.MURLANT) ? Integer.MAX_VALUE : command() / t.hp();
    }
}
