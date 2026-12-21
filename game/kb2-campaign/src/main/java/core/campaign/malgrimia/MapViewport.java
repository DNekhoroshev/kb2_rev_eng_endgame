package core.campaign.malgrimia;

import core.model.WorldMap;

/** Левый верхний угол видимого участка карты для отрисовки и проверки видимости берега. */
public record MapViewport(int x, int y) {
    public static final int SIZE = 5;

    public static MapViewport at(int heroX, int heroY) {
        return new MapViewport(origin(heroX), origin(heroY));
    }

    private static int origin(int position) {
        return Math.clamp(position - SIZE / 2, 0, WorldMap.SIZE - SIZE);
    }
}
