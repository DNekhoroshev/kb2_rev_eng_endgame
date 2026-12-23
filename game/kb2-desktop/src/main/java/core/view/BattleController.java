package core.view;

import com.badlogic.gdx.Input.Keys;
import core.model.Spell;
import core.model.battle.Battle;
import core.model.battle.BattleStack;

import java.util.Arrays;
import java.util.List;
import java.util.function.IntPredicate;

/** Курсор свободен до выбора команды. Правила и расход ресурсов определяет Battle. */
final class BattleController {
    enum Mode { SELECT, MOVE, SHOOT, FLY, SPELL_MENU, SPELL_TARGET, TELEPORT_DESTINATION, RETREAT_CONFIRM }

    private static final int[] KEYS = {
            Keys.ESCAPE, Keys.ENTER, Keys.NUMPAD_ENTER, Keys.F10, Keys.TAB, Keys.SPACE,
            Keys.M, Keys.S, Keys.F, Keys.U, Keys.E, Keys.B,
            Keys.UP, Keys.DOWN, Keys.LEFT, Keys.RIGHT, Keys.NUMPAD_1, Keys.NUMPAD_2, Keys.NUMPAD_3,
            Keys.NUMPAD_4, Keys.NUMPAD_6, Keys.NUMPAD_7, Keys.NUMPAD_8, Keys.NUMPAD_9
    };

    final Battle battle;
    final EliminationAnimation animation;
    Mode mode = Mode.SELECT;
    int x;
    int y;
    String message = "";
    List<Spell> spells = List.of();
    int spellIndex;
    private BattleStack teleportTarget;

    BattleController(Battle battle) {
        this.battle = battle;
        animation = new EliminationAnimation(battle);
        focus(battle.current());
    }

    void poll(IntPredicate pressed) {
        for (int key : KEYS) {
            if (pressed.test(key)) {
                press(key);
                return;
            }
        }
    }

    private void focus(BattleStack stack) {
        if (stack != null) {
            x = stack.x;
            y = stack.y;
        }
    }

    private void selectMode() {
        mode = Mode.SELECT;
        teleportTarget = null;
        focus(battle.current());
    }

    void press(int key) {
        if (animation.active() || battle.state() != Battle.State.HERO_TURN) {
            return;
        }
        message = "";
        if (key == Keys.ESCAPE) {
            if (mode != Mode.SELECT) {
                selectMode();
            }
            return;
        }
        if (key == Keys.ENTER || key == Keys.NUMPAD_ENTER) {
            confirm();
            return;
        }
        if (mode == Mode.RETREAT_CONFIRM) {
            return;
        }
        int dx = switch (key) {
            case Keys.LEFT, Keys.NUMPAD_1, Keys.NUMPAD_4, Keys.NUMPAD_7 -> -1;
            case Keys.RIGHT, Keys.NUMPAD_3, Keys.NUMPAD_6, Keys.NUMPAD_9 -> 1;
            default -> 0;
        };
        int dy = switch (key) {
            case Keys.UP, Keys.NUMPAD_7, Keys.NUMPAD_8, Keys.NUMPAD_9 -> -1;
            case Keys.DOWN, Keys.NUMPAD_1, Keys.NUMPAD_2, Keys.NUMPAD_3 -> 1;
            default -> 0;
        };
        if (mode == Mode.SPELL_MENU) {
            spellIndex = Math.floorMod(spellIndex + dy, spells.size());
        } else if (dx != 0 || dy != 0) {
            direction(dx, dy);
        } else if (mode == Mode.SELECT || mode == Mode.MOVE) {
            command(key);
        }
    }

    private void direction(int dx, int dy) {
        if (mode != Mode.MOVE) {
            x = Math.clamp(x + dx, 0, Battle.COLS - 1);
            y = Math.clamp(y + dy, 0, Battle.ROWS - 1);
            return;
        }
        int turn = battle.enemyTurns();
        BattleStack actor = battle.current();
        if (!battle.move(dx, dy)) {
            message = "Сюда пройти нельзя";
        } else if (actor.acted || battle.enemyTurns() != turn || battle.over()) {
            selectMode();
        } else {
            focus(actor);
        }
    }

    private void command(int key) {
        switch (key) {
            case Keys.F10 -> mode = Mode.RETREAT_CONFIRM;
            case Keys.E -> {
                battle.endHeroTurn();
                selectMode();
            }
            case Keys.B -> message = battle.deployReserve() ? "Резерв введён в бой" : "Резерв недоступен";
            case Keys.TAB -> {
                List<BattleStack> heroes = battle.heroes();
                int start = heroes.indexOf(battle.at(x, y));
                for (int i = 1; i <= heroes.size(); i++) {
                    if (battle.select(heroes.get((start + i) % heroes.size()))) {
                        selectMode();
                        break;
                    }
                }
            }
            case Keys.U -> {
                spells = Arrays.stream(Spell.values()).filter(s -> s.isBattle() && battle.spellCount(s) > 0).toList();
                if (!battle.spellAvailable()) {
                    message = "Волшебство в этом ходу недоступно";
                } else if (spells.isEmpty()) {
                    message = "Нет боевых заклинаний";
                } else {
                    mode = Mode.SPELL_MENU;
                    spellIndex = 0;
                }
            }
            case Keys.M, Keys.S, Keys.F, Keys.SPACE -> order(key);
        }
    }

    private void order(int key) {
        BattleStack actor = battle.at(x, y);
        if (!battle.select(actor)) {
            message = "Выберите свой отряд, который ещё не ходил";
            return;
        }
        switch (key) {
            case Keys.M -> mode = Mode.MOVE;
            case Keys.SPACE -> {
                battle.pass();
                selectMode();
            }
            case Keys.S -> {
                if (actor.shots == 0) {
                    message = "У отряда нет выстрелов";
                } else {
                    mode = Mode.SHOOT;
                    focusEnemy();
                }
            }
            case Keys.F -> {
                if (!actor.type.flying()) {
                    message = "Этот отряд не летает";
                } else if (actor.flew) {
                    message = "Отряд уже летал в этом ходу";
                } else {
                    mode = Mode.FLY;
                }
            }
        }
    }

    private void focusEnemy() {
        focus(battle.enemies().stream().filter(BattleStack::alive).findFirst().orElseThrow());
    }

    Spell spell() {
        return spells.get(spellIndex);
    }

    private void confirm() {
        BattleStack target = battle.at(x, y);
        switch (mode) {
            case RETREAT_CONFIRM -> battle.retreat();
            case SHOOT -> {
                if (battle.shoot(target)) {
                    selectMode();
                } else {
                    message = "Выберите отряд врага";
                }
            }
            case FLY -> {
                if (battle.fly(x, y)) {
                    selectMode();
                } else {
                    message = "Для посадки нужна свободная клетка травы";
                }
            }
            case SPELL_MENU -> {
                mode = Mode.SPELL_TARGET;
                if (!spell().onOwnStack()) {
                    focusEnemy();
                } else if (target == null || target.enemy) {
                    focus(battle.current());
                }
            }
            case SPELL_TARGET -> {
                if (target == null || spell().onOwnStack() == target.enemy) {
                    message = spell().onOwnStack() ? "Выберите свой отряд" : "Выберите отряд врага";
                } else if (spell() == Spell.TELEPORT) {
                    teleportTarget = target;
                    mode = Mode.TELEPORT_DESTINATION;
                } else if (battle.cast(spell(), target, x, y)) {
                    selectMode();
                }
            }
            case TELEPORT_DESTINATION -> {
                if (battle.cast(spell(), teleportTarget, x, y)) {
                    selectMode();
                } else {
                    message = "Для переноса нужна свободная клетка травы";
                }
            }
            case SELECT, MOVE -> { }
        }
    }
}
