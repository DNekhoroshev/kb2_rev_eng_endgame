package core.view;

import com.badlogic.gdx.Input.Keys;
import core.campaign.malgrimia.Campaign;
import core.model.Ability;
import core.model.Army;
import core.model.TroopType;

import java.util.ArrayList;
import java.util.List;
import java.util.function.IntPredicate;

/** Просмотр и перестановка отрядов по FUN_15ff_1faf и FUN_15ff_1e66. */
final class ArmyDialog {
    private enum Panel { CLOSED, FRONT, RESERVE }

    private static final String FRONT_TITLE = "БОЕВОЙ РАСЧЕТ";
    private static final String RESERVE_TITLE = "БОЕВОЙ РЕЗЕРВ";

    private final Campaign campaign;
    private final Army army;
    private Panel panel = Panel.CLOSED;
    // Шестая строка резерва временная. До выбора пары оба отряда остаются в своих слотах.
    private int pending = -1;
    private String message = "";

    ArmyDialog(Campaign campaign) {
        this.campaign = campaign;
        army = campaign.hero().army;
    }

    boolean poll(IntPredicate pressed) {
        if (army.isEmpty()) {
            return pressed.test(Keys.ANY_KEY) || pressed.test(Keys.ESCAPE);
        }
        if (pressed.test(Keys.ESCAPE)) {
            if (panel == Panel.CLOSED) {
                return true;
            }
            pending = -1;
            panel = Panel.CLOSED;
            message = "";
        } else if (pressed.test(Keys.TAB)) {
            panel = panel == Panel.RESERVE ? Panel.FRONT : Panel.RESERVE;
            message = "";
        } else if (panel != Panel.CLOSED) {
            int digit = MalgrimiaGame.digitPressed(pressed);
            if (digit >= 1 && digit <= 6) {
                select(digit);
            }
        }
        return false;
    }

    /** Нумерация на экране пропускает пустые слоты, сами слоты сохраняют порядок. */
    private List<Integer> rows(boolean reserve) {
        List<Integer> slots = new ArrayList<>(Army.FRONT);
        int end = reserve ? Army.SIZE : Army.FRONT;
        for (int i = reserve ? Army.FRONT : 0; i < end; i++) {
            if (i != pending && army.get(i) != null) {
                slots.add(i);
            }
        }
        if (reserve && pending >= 0) {
            slots.add(pending);
        }
        return slots;
    }

    private void select(int number) {
        boolean reserve = panel == Panel.RESERVE;
        List<Integer> slots = rows(reserve);
        if (number > slots.size()) {
            message = "Нет такого отряда";
            return;
        }
        int source = slots.get(number - 1);
        message = "";
        if (pending >= 0) {
            if (!reserve) {
                message = "Сначала завершите обмен в резерве";
                return;
            }
            if (source != pending && !campaign.swapSlots(source, pending)) {
                return;
            }
            pending = -1;
        } else {
            int target = army.firstFreeOpposite(source);
            if (target >= 0) {
                if (!campaign.swapSlots(source, target)) {
                    return;
                }
            } else if (reserve) {
                message = "Расчет полон. Сначала переведите отряд в резерв";
                return;
            } else {
                pending = source;
            }
        }
        panel = reserve ? Panel.FRONT : Panel.RESERVE;
    }

    void draw(Canvas c, Assets assets) {
        boolean open = panel != Panel.CLOSED;
        String hint = open ? "Tab-расчет/резерв   1..6-Выбор воинов   Esc-Выход" : "Tab-резерв   Esc-Выход";
        boolean empty = army.isEmpty();
        MapDialogFrame.draw(c, assets, campaign, empty ? "Нажмите любую клавишу для выхода" : hint);
        if (empty) {
            c.text("ВОЙСКО ОТСУТСТВУЕТ !", 184, 150, Canvas.WHITE);
            return;
        }
        List<Integer> front = rows(false);
        for (int i = 0; i < front.size(); i++) {
            drawTroop(c, assets, army.get(front.get(i)), MapDialogFrame.MAP_Y + i * 60);
        }
        title(c, FRONT_TITLE, 240, 24, !open);
        if (front.isEmpty() && pending < 0) {
            c.text("Все отряды в резерве", 168, 144, Canvas.WHITE);
            c.text("В бой первым выйдет первый отряд резерва", 88, 160, Canvas.WHITE);
        }
        if (open) {
            c.fillRect(8, 230, 480, 92, Canvas.BLACK);
            c.fillRect(8, 229, 480, 2, Canvas.WHITE);
            title(c, FRONT_TITLE, 40, 240, panel == Panel.FRONT);
            title(c, RESERVE_TITLE, 352, 240, panel == Panel.RESERVE);
            drawList(c, front, 24);
            drawList(c, rows(true), 336);
            String note = message;
            if (note.isEmpty() && pending >= 0) {
                note = panel == Panel.RESERVE ? "Выберите отряд резерва для обмена. 6 - отмена"
                        : "Tab - вернуться в резерв для обмена";
            }
            c.text(note, 24, 308, Canvas.YELLOW);
        }
    }

    private static void title(Canvas c, String text, int x, int y, boolean active) {
        if (active) {
            c.fillRect(x, y, text.length() * 8, 8, Canvas.EGA[4]);
        }
        c.text(text, x, y, Canvas.WHITE);
    }

    private void drawTroop(Canvas c, Assets assets, Army.Stack stack, int y) {
        TroopType t = campaign.catalog().get(stack.type());
        long count = stack.count();
        c.blitSprite(assets.tileSprite(0), 8, y, 96, 60, false);
        c.blitSprite(assets.troopSprite(t.id()), 8, y, 96, 60, true);
        c.fillRect(104, y + 59, 384, 1, Canvas.WHITE);
        c.text(t.name(), 120, y + 10, Canvas.WHITE);
        c.text(Long.toString(count), 200, y + 10, Canvas.WHITE);
        c.text("Удар  :" + count * t.attack(), 240, y + 26, Canvas.WHITE);
        c.text("Защита:" + count * t.hp(), 240, y + 34, Canvas.WHITE);
        if (t.has(Ability.MURLANT)) {
            c.text("Недели: " + t.lifeWeeks(), 320, y + 50, Canvas.WHITE);
        } else {
            boolean controlled = count <= campaign.hero().commandLimit(t);
            title(c, controlled ? "Контролируются" : "Вышли из-под контроля", 120, y + 50, !controlled);
        }
    }

    private void drawList(Canvas c, List<Integer> slots, int x) {
        for (int i = 0; i < slots.size(); i++) {
            Army.Stack stack = army.get(slots.get(i));
            String name = campaign.catalog().get(stack.type()).name();
            int y = 256 + i * 8;
            c.text((i + 1) + ") " + name, x, y, Canvas.WHITE);
            String count = Integer.toString(stack.count());
            c.text(count, Math.min(x + 104, 488 - count.length() * 8), y, Canvas.WHITE);
        }
    }
}
