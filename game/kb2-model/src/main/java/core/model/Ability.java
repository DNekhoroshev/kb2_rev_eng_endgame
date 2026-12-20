package core.model;

/** Особые свойства отряда. Задаются явно в описании типа, а не выводятся из номера. */
public enum Ability {
    GROWS_BY_KILLS, POISON, POISON_IMMUNE, VAMPIRIC, VAMPIRE_IMMUNE, MIN_ONE_KILL, MIN_KILL_IMMUNE,
    ALWAYS_MAX, HALVING, TRIPLE_DAMAGE,
    /** Ритуальные МУРЛАНТЫ: без содержания, всегда послушны, имеют срок жизни. */
    MURLANT,
    /** КРАКЕНЫ: уцелевшая цель пропускает следующий ход. */
    BINDING,
    /** МОРОКИ: на их атаку нет ответного удара. */
    NO_RETALIATION,
    INFECTION_IMMUNE
}
