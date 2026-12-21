package core.view;

import core.campaign.malgrimia.Campaign;
import core.model.WorldMap;

/** Обзор континента по FUN_1968_4eb2. Одна клетка занимает 4×3 пикселя EGA. */
final class ContinentMap {
    private static final int LEFT = 120;
    private static final int TOP = 40;
    private static final int CELL_W = 4;
    private static final int CELL_H = 3;

    private ContinentMap() {
    }

    static void draw(Canvas canvas, Campaign campaign, boolean full) {
        canvas.fillRect(0, 0, Canvas.W, 17, Canvas.BLACK);
        canvas.rect(0, 0, Canvas.W, 17, Canvas.WHITE);
        String hint = campaign.ownsContinentMap()
                ? "Space - открыть/закрыть карту   Esc - выход"
                : "Esc - выход, если все понятно";
        canvas.text(hint, 16, 5, Canvas.WHITE);
        canvas.text(":" + campaign.dayPoints(), 600, 5, Canvas.WHITE);

        canvas.fillRect(104, 22, 288, 232, Canvas.BLACK);
        canvas.rect(104, 22, 288, 232, Canvas.WHITE);
        canvas.fillRect(105, 36, 286, 2, Canvas.WHITE);
        canvas.fillRect(105, 239, 286, 2, Canvas.WHITE);
        canvas.text("МАЛЬГРИМИЯ", 208, 26, Canvas.WHITE);
        for (int y = 0; y < WorldMap.SIZE; y++) {
            for (int x = 0; x < WorldMap.SIZE; x++) {
                int tile = campaign.overviewTile(x, y, full);
                if (tile != Campaign.UNKNOWN_TILE) {
                    canvas.fillRect(LEFT + x * CELL_W, TOP + y * CELL_H, CELL_W, CELL_H, color(tile));
                }
            }
        }
        canvas.text("С", 244, 41, Canvas.WHITE);
        canvas.text("Ю", 244, 229, Canvas.WHITE);
        canvas.text("З", 110, 136, Canvas.WHITE);
        canvas.text("В", 383, 136, Canvas.WHITE);
        canvas.text("X: " + campaign.x(), 160, 244, Canvas.WHITE);
        canvas.text("Y: " + campaign.y(), 296, 244, Canvas.WHITE);
        // Как в FUN_1968_4e61, маркер занимает ровно одну клетку поверх рельефа.
        canvas.fillRect(LEFT + campaign.x() * CELL_W, TOP + campaign.y() * CELL_H, CELL_W, CELL_H, Canvas.RED);
    }

    static int color(int tile) {
        return switch (tile) {
            case Campaign.UNKNOWN_TILE -> Canvas.BLACK;
            case WorldMap.CASTLE_LEFT, WorldMap.CASTLE_RIGHT, WorldMap.SHIP -> Canvas.WHITE;
            case WorldMap.CASTLE_GATE, WorldMap.BLACK_ROCK -> Canvas.DARK_GRAY;
            case WorldMap.BRIDGE -> Canvas.GRAY;
            case WorldMap.TOWN, WorldMap.DWELLING, WorldMap.CHEST, WorldMap.LOCKED_GATE -> Canvas.EGA[13];
            case WorldMap.DEEP_WATER -> Canvas.DARK_BLUE;
            default -> switch (WorldMap.bank(tile)) {
                case 2 -> Canvas.YELLOW;
                case 3 -> Canvas.EGA[9];
                case 4 -> Canvas.EGA[2];
                case 5 -> Canvas.EGA[6];
                default -> Canvas.GREEN;
            };
        };
    }
}
