package core.model.battle;

import core.model.Ability;
import core.model.Army;
import core.model.Rng;
import core.model.Spell;
import core.model.SpellBook;
import core.model.TroopCatalog;
import core.model.TroopType;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.stream.Stream;

/**
 * Пошаговый бой на поле 6×5 (FUN_1ece_5946). Игрок отдаёт приказы текущему стеку; когда все его стеки
 * походили, ход врага выполняется сразу.
 */
public final class Battle {
    public static final int COLS = 6;
    public static final int ROWS = 5;

    public enum State { HERO_TURN, ENEMY_TURN, WON, LOST }

    public record Enemy(TroopType type, int count) {
    }

    /** За один ход могут погибнуть несколько отрядов, а их клетки — занять другие. */
    public record Elimination(BattleStack.Snapshot fallen, List<BattleStack.Snapshot> survivors, String report) {
    }

    private final List<BattleStack> heroes = new ArrayList<>();
    private final List<BattleStack> enemies = new ArrayList<>();
    private final List<BattleStack> reserve = new ArrayList<>();
    private final List<String> log = new ArrayList<>();
    private final List<Elimination> eliminations = new ArrayList<>();
    private final List<BattleRule> rules;
    private final int[] shieldUsed = new int[256];
    private final BattleSettings settings;
    private final SpellBook spells;
    private final Rng rng;
    private final BattleField field;

    private State state = State.HERO_TURN;
    private BattleStack current;
    private BattleStack frozen;
    private boolean spellCast;
    private int enemyTurns;

    public Battle(Army army, TroopCatalog troops, List<Enemy> foes, BattleSettings settings, SpellBook spells,
                  List<BattleRule> rules, Rng rng) {
        this.settings = settings;
        this.spells = spells;
        this.rules = List.copyOf(rules);
        this.rng = rng;
        this.field = new BattleField(rng);
        for (int i = 0; i < Army.SIZE; i++) {
            Army.Stack s = army.get(i);
            if (s == null) {
                continue;
            }
            BattleStack b = new BattleStack(troops.get(s.type()), s.count(), false, i);
            if (i < Army.FRONT) {
                b.x = 0;
                b.y = heroes.size();
                heroes.add(b);
            } else {
                reserve.add(b);
            }
        }
        for (Enemy e : foes) {
            int slot = enemies.size();
            if (slot == ROWS) {
                break;
            }
            BattleStack b = new BattleStack(e.type(), e.count(), true, slot);
            b.x = COLS - 1;
            b.y = ROWS - 1 - slot;
            enemies.add(b);
        }
    }

    /** Начинает бой: с вероятностью 1/2 первым ходит враг. */
    public void start() {
        if (heroes.isEmpty()) {
            deployReserve();
        }
        checkEnd();
        if (!over() && rng.random(30) < 15) {
            enemyTurn();
        }
        if (!over()) {
            heroTurn();
            advance();
        }
    }

    // ---------------------------------------------------------------- состояние

    public State state() {
        return state;
    }

    public boolean over() {
        return state == State.WON || state == State.LOST;
    }

    public BattleStack current() {
        return current;
    }

    public BattleField field() {
        return field;
    }

    public int spellCount(Spell spell) {
        return spells.count(spell);
    }

    public List<BattleStack> heroes() {
        return heroes;
    }

    public List<BattleStack> enemies() {
        return enemies;
    }

    public List<BattleStack> reserve() {
        return reserve;
    }

    public List<String> log() {
        return log;
    }

    public List<Elimination> eliminations() {
        return Collections.unmodifiableList(eliminations);
    }

    public int enemyTurns() {
        return enemyTurns;
    }

    public boolean spellAvailable() {
        return !spellCast && settings.magicPower() > 0;
    }

    public void message(String text) {
        log.add(text);
    }

    public BattleStack at(int x, int y) {
        for (BattleStack s : heroes) {
            if (s.alive() && s.x == x && s.y == y) {
                return s;
            }
        }
        for (BattleStack s : enemies) {
            if (s.alive() && s.x == x && s.y == y) {
                return s;
            }
        }
        return null;
    }

    public boolean free(int x, int y) {
        return field.passable(x, y) && at(x, y) == null;
    }

    public List<int[]> freeAround(int x, int y) {
        List<int[]> out = new ArrayList<>();
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if ((dx != 0 || dy != 0) && free(x + dx, y + dy)) {
                    out.add(new int[]{x + dx, y + dy});
                }
            }
        }
        return out;
    }

    // ---------------------------------------------------------------- приказы игрока

    /** Выбрать другой ещё не ходивший стек. */
    public boolean select(BattleStack s) {
        if (state != State.HERO_TURN || !heroes.contains(s) || !s.alive() || s.acted || s.outOfControl) {
            return false;
        }
        current = s;
        return true;
    }

    /** Один шаг в соседнюю клетку; шаг на врага — атака. */
    public boolean move(int dx, int dy) {
        if (state != State.HERO_TURN || (dx == 0 && dy == 0) || Math.abs(dx) > 1 || Math.abs(dy) > 1) {
            return false;
        }
        BattleStack s = current;
        int x = s.x + dx;
        int y = s.y + dy;
        if (!field.passable(x, y)) {
            return false;
        }
        BattleStack target = at(x, y);
        if (target == null) {
            s.x = x;
            s.y = y;
            if (--s.movesLeft <= 0) {
                finish(s);
            }
            return true;
        }
        if (!target.enemy && !target.outOfControl) {
            return false;
        }
        melee(s, target);
        finish(s);
        return true;
    }

    public boolean shoot(BattleStack target) {
        if (state != State.HERO_TURN || current.shots <= 0 || target == null || !target.enemy || !target.alive()) {
            return false;
        }
        current.shots--;
        strike(current, target);
        finish(current);
        return true;
    }

    /** Один перелёт за ход отряда, без расхода шагов и заклинаний. */
    public boolean fly(int x, int y) {
        if (state != State.HERO_TURN || !current.type.flying() || current.flew || !free(x, y)) {
            return false;
        }
        current.x = x;
        current.y = y;
        current.flew = true;
        return true;
    }

    /** E передаёт ход всей армии, пробел пропускает действие одного отряда. */
    public void endHeroTurn() {
        if (state == State.HERO_TURN) {
            heroes.forEach(s -> s.acted = true);
            advance();
        }
    }

    public void pass() {
        if (state == State.HERO_TURN) {
            finish(current);
        }
    }

    /** Ввод следующего стека из резерва в свободную клетку левой колонки. */
    public boolean deployReserve() {
        if (reserve.isEmpty() || heroes.stream().filter(BattleStack::alive).count() >= Army.FRONT) {
            return false;
        }
        for (int y = 0; y < ROWS; y++) {
            if (free(0, y)) {
                BattleStack s = reserve.removeFirst();
                s.x = 0;
                s.y = y;
                s.acted = true;
                heroes.add(s);
                message("Из резерва: " + s.type.name());
                return true;
            }
        }
        return false;
    }

    public void retreat() {
        if (!over()) {
            state = State.LOST;
        }
    }

    /** Одно боевое заклинание за ход. Для ТЕЛЕПОРТа нужны {@code target} и свободная клетка (x, y). */
    public boolean cast(Spell spell, BattleStack target, int x, int y) {
        if (state != State.HERO_TURN || !spellAvailable() || !spell.isBattle() || target == null || !target.alive()
                || spells.count(spell) == 0 || spell.onOwnStack() == target.enemy) {
            return false;
        }
        int p = settings.magicPower();
        if (spell == Spell.TELEPORT && !free(x, y)) {
            return false;
        }
        message("Волшебство: " + spell.title);
        switch (spell) {
            case TELEPORT -> {
                target.x = x;
                target.y = y;
            }
            case CLONE -> {
                target.pool += 30L * p;
                target.count = (int) Math.min(target.fighters(), 0xFFFF);
            }
            case LIGHTNING -> report(target, Damage.apply(target, 80L * p), 80L * p);
            case CLUB -> report(target, Damage.apply(target, 50L * p), 50L * p);
            case FREEZE -> frozen = target;
            case RESURRECT -> resurrect(target, p);
            case INFECTION -> {
                if (target.type.has(Ability.INFECTION_IMMUNE)) {
                    message(target.type.name() + " не боятся инфекции");
                } else {
                    target.infection = 1;
                }
            }
            default -> throw new IllegalStateException(spell.name());
        }
        spells.use(spell);
        spellCast = true;
        checkEnd();
        return true;
    }

    /** Ошибка оригинала сохранена: к численности прибавляется весь (H+50P)/hp. */
    private void resurrect(BattleStack s, int p) {
        long raised = s.count + (s.pool + 50L * p) / s.type.hp();
        if (raised > s.initialCount) {
            s.count = s.initialCount;
            s.pool = (long) s.initialCount * s.type.hp();
        } else {
            s.count = (int) raised;
            s.pool += 50L * p;
        }
    }

    // ---------------------------------------------------------------- ходы

    private void heroTurn() {
        state = State.HERO_TURN;
        spellCast = false;
        if (heroes.stream().noneMatch(BattleStack::alive)) {
            deployReserve();
        }
        for (BattleRule r : rules) {
            r.beforeHeroTurn(this);
        }
        for (BattleStack s : heroes) {
            if (!s.alive()) {
                continue;
            }
            s.retaliations = s.type.retaliations();
            s.movesLeft = s.type.moves();
            s.flew = false;
            s.acted = s.bound;
            s.bound = false;
            s.outOfControl = !s.type.has(Ability.MURLANT) && s.count > settings.command() / s.type.hp();
        }
        for (BattleStack s : new ArrayList<>(heroes)) {
            if (s.alive() && s.outOfControl && !s.acted && !over()) {
                rampage(s);
                s.acted = true;
            }
        }
    }

    /** Следующий стек игрока; если все походили — ход врага и новый ход игрока. */
    private void advance() {
        // стек, которым нельзя командовать, не должен зациклить игру: ограничиваем число пустых кругов
        for (int round = 0; round < 1000 && !over(); round++) {
            for (BattleStack s : heroes) {
                if (s.alive() && !s.acted) {
                    current = s;
                    return;
                }
            }
            current = null;
            enemyTurn();
            if (!over()) {
                heroTurn();
            }
        }
        if (!over()) {
            state = State.LOST;
        }
    }

    private void finish(BattleStack s) {
        s.acted = true;
        checkEnd();
        if (!over()) {
            advance();
        }
    }

    /** Вышедший из-под контроля стек бьёт соседа (своего или чужого) либо бродит. */
    private void rampage(BattleStack s) {
        message(s.type.name() + " не слушаются!");
        BattleStack victim = heroes.stream().filter(o -> o != s && o.alive() && s.adjacent(o)).findFirst()
                .or(() -> enemies.stream().filter(o -> o.alive() && s.adjacent(o)).findFirst()).orElse(null);
        if (victim != null) {
            melee(s, victim);
            checkEnd();
            return;
        }
        for (int step = 0; step < s.type.moves(); step++) {
            List<int[]> cells = freeAround(s.x, s.y);
            if (cells.isEmpty()) {
                return;
            }
            int[] c = cells.get(rng.random(cells.size()));
            s.x = c[0];
            s.y = c[1];
        }
    }

    private void enemyTurn() {
        state = State.ENEMY_TURN;
        enemyTurns++;
        for (BattleStack s : enemies) {
            s.retaliations = s.type.retaliations();
        }
        for (BattleRule r : rules) {
            r.beforeEnemyTurn(this);
        }
        checkEnd();
        for (BattleStack s : enemies) {
            if (over()) {
                return;
            }
            if (!s.alive()) {
                continue;
            }
            if (s == frozen) {
                frozen = null;
                message(s.type.name() + " заморожены");
                continue;
            }
            tickInfection(s);
            if (s.alive()) {
                EnemyAi.act(this, s);
            }
            checkEnd();
        }
    }

    private void tickInfection(BattleStack s) {
        int p = settings.magicPower();
        switch (s.infection) {
            case 1 -> s.infection = 2;
            case 2 -> {
                report(s, Damage.apply(s, 30L * p), 30L * p);
                s.infection = 3;
            }
            case 3 -> {
                report(s, Damage.apply(s, 50L * p), 50L * p);
                s.infection = 0;
            }
            default -> {
            }
        }
    }

    private void checkEnd() {
        if (over()) {
            return;
        }
        if (enemies.stream().noneMatch(BattleStack::alive)) {
            state = State.WON;
        } else if (heroes.stream().noneMatch(BattleStack::alive) && reserve.isEmpty()) {
            state = State.LOST;
        }
    }

    // ---------------------------------------------------------------- удары

    /** Ближняя атака с ответным ударом. */
    void melee(BattleStack att, BattleStack def) {
        strike(att, def);
        if (def.alive() && att.type.has(Ability.BINDING) && !def.type.has(Ability.MIN_KILL_IMMUNE)) {
            def.bound = true;
            message(def.type.name() + " опутаны");
        }
        if (def.alive() && att.alive() && def.retaliations > 0 && !att.type.has(Ability.NO_RETALIATION)) {
            def.retaliations--;
            strike(def, att);
        }
    }

    void strike(BattleStack att, BattleStack def) {
        long dmg = Damage.roll(att, def, settings.damageBonus(), settings.troopOfWeek(), rng);
        int id = def.type.id();
        if (shieldUsed[id] < def.type.shield()) {
            shieldUsed[id]++;
            dmg = 0;
        }
        report(def, Damage.apply(def, dmg), dmg);
    }

    private void report(BattleStack def, int killed, long dmg) {
        String report = def.type.name() + ": урон " + dmg + ", погибло " + killed;
        message(report);
        if (killed > 0 && !def.alive()) {
            var survivors = Stream.concat(heroes.stream(), enemies.stream())
                    .filter(BattleStack::alive).map(BattleStack::snapshot).toList();
            eliminations.add(new Elimination(def.snapshot(), survivors, report));
        }
    }

    // ---------------------------------------------------------------- итог

    /** Переносит выживших в армию; стеки сверх подчинения уходят. */
    public void writeBack(Army army) {
        List<BattleStack> all = new ArrayList<>(heroes);
        all.addAll(reserve);
        for (BattleStack s : all) {
            boolean deserts = !s.type.has(Ability.MURLANT) && s.count > settings.command() / s.type.hp();
            army.set(s.slot, s.alive() && !deserts ? new Army.Stack(s.type.id(), Math.min(s.count, 0xFFFF)) : null);
        }
    }

    /** Добыча {@code Σ count₀ · (cost div 2)}. */
    public long loot() {
        return enemies.stream().mapToLong(s -> (long) s.initialCount * (s.type.cost() / 2)).sum();
    }
}
