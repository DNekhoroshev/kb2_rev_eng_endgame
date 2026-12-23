package core.view;

import core.model.Spell;
import core.model.battle.Battle;
import core.model.battle.BattleStack;

/** Поле 6×5 в исходном масштабе EGA. Курсор накладывается последним. */
final class BattleRenderer {
    private static final int W = 96;
    private static final int H = 60;
    private static final int LEFT = (Canvas.W - W * Battle.COLS) / 2;
    private static final int TOP = 18;

    private BattleRenderer() {
    }

    static void draw(Canvas c, Assets assets, BattleController ui, boolean cursorVisible) {
        Battle b = ui.battle;
        c.clear(Canvas.BLACK);
        c.fillRect(LEFT - 4, 0, W * Battle.COLS + 8, TOP + H * Battle.ROWS + 4, Canvas.GRAY);
        c.rect(LEFT - 4, 0, W * Battle.COLS + 8, TOP + H * Battle.ROWS + 4, Canvas.WHITE);
        c.fillRect(LEFT, 3, W * Battle.COLS, 11, Canvas.BLACK);
        for (int y = 0; y < Battle.ROWS; y++) {
            for (int x = 0; x < Battle.COLS; x++) {
                int tile = switch (b.field().at(x, y)) {
                    case GRASS -> 0;
                    case FOREST -> 0x40;
                    case WATER -> 0x30;
                    case ROCK -> 0x50;
                };
                c.blitSprite(assets.tileSprite(tile), LEFT + x * W, TOP + y * H, W, H, false);
            }
        }
        if (ui.animation.active()) {
            Battle.Elimination event = ui.animation.current();
            BattleStack.Snapshot fallen = event.fallen();
            c.text(fallen.type().name() + "  /  Отряд уничтожен", LEFT + 8, 5, Canvas.WHITE);
            for (BattleStack.Snapshot s : event.survivors()) {
                drawStack(c, assets, s);
            }
            ui.animation.draw(c, assets, LEFT + fallen.x() * W, TOP + fallen.y() * H);
            c.text(event.report(), LEFT, 338, Canvas.WHITE);
            return;
        }
        c.text(header(ui), LEFT + 8, 5, Canvas.WHITE);
        for (BattleStack s : b.heroes()) {
            drawStack(c, assets, s);
        }
        for (BattleStack s : b.enemies()) {
            drawStack(c, assets, s);
        }
        if (ui.mode == BattleController.Mode.SPELL_MENU) {
            drawSpells(c, ui);
        } else if (ui.mode == BattleController.Mode.RETREAT_CONFIRM) {
            panel(c, 132, 132, 376, 72);
            c.textCenter("Сдаться и закончить поход?", 146, Canvas.YELLOW);
            c.textCenter("Поражение на Мальгримии завершает игру.", 164, Canvas.WHITE);
            c.textCenter("Enter - сдаться    Esc - отмена", 182, Canvas.GREEN);
        } else if (cursorVisible) {
            int color = switch (ui.mode) {
                case SELECT -> Canvas.BLACK;
                case MOVE -> Canvas.YELLOW;
                case SHOOT -> Canvas.RED;
                default -> Canvas.WHITE;
            };
            int x = LEFT + ui.x * W;
            int y = TOP + ui.y * H;
            c.rect(x, y, W, H, color);
            c.rect(x + 1, y + 1, W - 2, H - 2, color);
        }
        c.text(hint(ui), LEFT, 326, Canvas.GRAY);
        if (!ui.message.isEmpty()) {
            c.text(ui.message, LEFT, 338, Canvas.YELLOW);
        } else if (!b.log().isEmpty()) {
            c.text(b.log().getLast(), LEFT, 338, Canvas.WHITE);
        }
    }

    private static void drawStack(Canvas c, Assets assets, BattleStack s) {
        if (s.alive()) {
            drawStack(c, assets, s.snapshot());
        }
    }

    private static void drawStack(Canvas c, Assets assets, BattleStack.Snapshot s) {
        int x = LEFT + s.x() * W;
        int y = TOP + s.y() * H;
        c.blitSprite(assets.troopSprite(s.type().id()), x, y, W, H, true, s.enemy());
        String count = String.valueOf(s.count());
        int width = count.length() * 8;
        c.fillRect(x + W - width - 2, y + H - 10, width + 2, 10, Canvas.BLACK);
        c.text(count, x + W - width - 1, y + H - 9, Canvas.WHITE);
        if (s.outOfControl() || s.bound()) {
            c.fillRect(x + 3, y + 3, 10, 10, Canvas.BLACK);
            c.text(s.outOfControl() ? "!" : "П", x + 4, y + 4, s.outOfControl() ? Canvas.RED : Canvas.CYAN);
        }
    }

    private static String header(BattleController ui) {
        BattleStack s = ui.battle.at(ui.x, ui.y);
        return switch (ui.mode) {
            case SHOOT -> "Выстрел: " + ui.battle.current().type.name() + "  /  Выберите врага";
            case FLY -> "Полёт: " + ui.battle.current().type.name() + "  /  Выберите место посадки";
            case SPELL_MENU -> "Выбор волшебства";
            case SPELL_TARGET -> ui.spell().title + (ui.spell().onOwnStack()
                    ? "  /  Выберите свой отряд" : "  /  Выберите врага");
            case TELEPORT_DESTINATION -> "ТЕЛЕПОРТ  /  Выберите свободную клетку";
            case RETREAT_CONFIRM -> "Бегство";
            case MOVE, SELECT -> describe(s);
        };
    }

    private static String describe(BattleStack s) {
        if (s == null) {
            return "Выберите свой отряд стрелками или клавишей Tab";
        }
        String name = s.type.name() + "  ";
        if (s.enemy) {
            return name + "Враг  /  Удар:" + s.type.attack() + "  /  Здоровье:" + s.pool;
        }
        if (s.outOfControl || s.acted) {
            return name + (s.outOfControl ? "Не подчиняется" : "Ход завершён");
        }
        return name + "Движение(M):" + s.movesLeft
                + (s.shots > 0 ? " / Удар(S):" + s.shots : "")
                + (s.type.flying() && !s.flew ? " / Полёт(F)" : "");
    }

    private static String hint(BattleController ui) {
        return switch (ui.mode) {
            case SELECT -> "Tab отряд  U магия  B резерв  Пробел пропуск  E ход врага  F10 бегство";
            case MOVE -> "Стрелки - шаг или удар  Пробел - пропуск  Esc - выбор отряда";
            case RETREAT_CONFIRM -> "";
            default -> "Стрелки - выбор  Enter - подтвердить  Esc - отмена";
        };
    }

    private static void panel(Canvas c, int x, int y, int w, int h) {
        c.fillRect(x, y, w, h, Canvas.BLACK);
        c.rect(x, y, w, h, Canvas.WHITE);
        c.rect(x + 2, y + 2, w - 4, h - 4, Canvas.GRAY);
    }

    private static void drawSpells(Canvas c, BattleController ui) {
        int h = 40 + ui.spells.size() * 16;
        int y = TOP + (H * Battle.ROWS - h) / 2;
        panel(c, 192, y, 256, h);
        c.textCenter("Боевые заклинания", y + 12, Canvas.YELLOW);
        for (int i = 0; i < ui.spells.size(); i++) {
            Spell spell = ui.spells.get(i);
            int row = y + 32 + i * 16;
            if (i == ui.spellIndex) {
                c.fillRect(200, row - 3, 240, 14, Canvas.DARK_BLUE);
            }
            c.text(spell.title, 208, row, Canvas.WHITE);
            c.text("x" + ui.battle.spellCount(spell), 392, row, Canvas.WHITE);
        }
    }
}
