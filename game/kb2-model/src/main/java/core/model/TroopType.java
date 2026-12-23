package core.model;

import java.util.Set;

/**
 * Тип войск.
 *
 * @param shield    сколько первых попаданий за бой не наносят урона (общий счётчик на тип)
 * @param lifeWeeks срок жизни МУРЛАНТОВ в неделях (для остальных 0)
 * @param bodyType старший байт исходного поля cost МУРЛАНТОВ, нужен для экрана статуса
 */
public record TroopType(int id, String name, int cost, int moves, boolean flying, int retaliations, int shots,
                        int hp, int attack, int shield, int lifeWeeks, Set<Ability> abilities, int bodyType) {

    public TroopType {
        abilities = Set.copyOf(abilities);
    }

    public TroopType(int id, String name, int cost, int moves, boolean flying, int retaliations, int shots,
                     int hp, int attack, int shield, int lifeWeeks, Set<Ability> abilities) {
        this(id, name, cost, moves, flying, retaliations, shots, hp, attack, shield, lifeWeeks, abilities, 0);
    }

    public boolean has(Ability a) {
        return abilities.contains(a);
    }

    public TroopType withLifeWeeks(int weeks) {
        return new TroopType(id, name, cost, moves, flying, retaliations, shots, hp, attack, shield, weeks, abilities,
                bodyType);
    }

    public TroopType withStats(int newHp, int newAttack) {
        return new TroopType(id, name, cost, moves, flying, retaliations, shots, newHp, newAttack, shield, lifeWeeks,
                abilities, bodyType);
    }
}
