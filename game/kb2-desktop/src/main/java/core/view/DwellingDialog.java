package core.view;

import com.badlogic.gdx.Input.Keys;
import core.campaign.malgrimia.Campaign;
import core.model.TroopType;

import java.util.Locale;
import java.util.function.IntPredicate;

/** Пирамида воинов по FUN_1968_44ed. Карта под окном остаётся видна. */
final class DwellingDialog {

    private final Campaign campaign;
    private final String id;
    private final TroopType troop;
    private String quantity = "";
    private String message = "";

    DwellingDialog(Campaign campaign, String id) {
        this.campaign = campaign;
        this.id = id;
        troop = campaign.catalog().get(campaign.object("dwelling", id).troop());
    }

    /** Возвращает true при выходе. После покупки можно продолжать наём. */
    boolean poll(IntPredicate pressed) {
        if (pressed.test(Keys.ESCAPE)) {
            return true;
        }
        if (pressed.test(Keys.BACKSPACE)) {
            if (!quantity.isEmpty()) {
                quantity = quantity.substring(0, quantity.length() - 1);
            }
            message = "";
        } else if (pressed.test(Keys.ENTER) || pressed.test(Keys.NUMPAD_ENTER)) {
            if (!quantity.isEmpty()) {
                hire(Integer.parseInt(quantity));
            }
        } else if (pressed.test(Keys.M)) {
            int count = campaign.maxRecruit(id);
            if (count > 0) {
                hire(count);
            } else {
                message = "Сейчас нельзя нанять ни одного воина";
            }
        } else {
            int digit = MalgrimiaGame.digitPressed(pressed);
            if (digit >= 0 && quantity.length() < 6 && (digit != 0 || !quantity.isEmpty())) {
                quantity += digit;
                message = "";
            }
        }
        return false;
    }

    private void hire(int count) {
        if (campaign.recruit(id, count)) {
            quantity = "";
        }
        message = campaign.lastMessage();
    }

    void draw(Canvas c, Assets assets) {
        c.blitSprite(assets.troopSprite(troop.id()), MapDialogFrame.MAP_X + 192, MapDialogFrame.MAP_Y + 120,
                96, 60, true);
        MapDialogFrame.draw(c, assets, campaign, "Введите количество   Esc-Выход");

        c.fillRect(8, 230, 480, 92, Canvas.BLACK);
        c.fillRect(8, 229, 480, 2, Canvas.WHITE);
        c.text(troop.name().toUpperCase(Locale.ROOT), 16, 240, Canvas.WHITE);
        String money = "Деньги: $" + campaign.hero().gold;
        c.text(money, Math.min(336, 480 - money.length() * 8), 240, Canvas.WHITE);
        String stock = "Имеется: " + campaign.dwellingStock(id);
        c.text(stock, 16, 256, Canvas.WHITE);
        c.text("Стоимость: $" + troop.cost(), Math.max(128, 24 + stock.length() * 8), 256, Canvas.WHITE);
        c.text(message, 16, 268, Canvas.WHITE);
        c.text("Движение: " + troop.moves(), 16, 280, Canvas.WHITE);
        c.text("Защита  : " + troop.hp(), 16, 288, Canvas.WHITE);
        c.text("Удар    : " + troop.attack(), 16, 296, Canvas.WHITE);
        c.text("Летает? : " + (troop.flying() ? "Да" : "Нет"), 16, 304, Canvas.WHITE);
        String limit = "Вы можете нанять: " + campaign.recruitCapacity(troop);
        c.text(limit, Math.min(288, 480 - limit.length() * 8), 280, Canvas.WHITE);
        c.text("Сколько? " + quantity, 360, 304, Canvas.WHITE);
    }
}
