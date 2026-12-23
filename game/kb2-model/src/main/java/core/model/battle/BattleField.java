package core.model.battle;

import core.model.Rng;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

/** Рельеф неизменен в течение боя. Отряды хранятся отдельно. */
public final class BattleField {
    public enum Terrain { GRASS, FOREST, WATER, ROCK }

    private static final Terrain[] OBSTACLES = {Terrain.FOREST, Terrain.WATER, Terrain.ROCK};
    private final Terrain[][] cells = new Terrain[Battle.COLS][Battle.ROWS];

    /** В Мальгримии допускаются все три вида препятствий из FUN_1ece_0f36. */
    BattleField(Rng rng) {
        List<Integer> candidates = new ArrayList<>();
        for (int x = 0; x < Battle.COLS; x++) {
            Arrays.fill(cells[x], Terrain.GRASS);
            if (x > 0 && x < Battle.COLS - 1) {
                for (int y = 0; y < Battle.ROWS; y++) {
                    candidates.add(x * Battle.ROWS + y);
                }
            }
        }
        int remaining = rng.random(6);
        int grass = Battle.COLS * Battle.ROWS;
        while (remaining > 0 && !candidates.isEmpty()) {
            int cell = candidates.remove(rng.random(candidates.size()));
            int x = cell / Battle.ROWS;
            int y = cell % Battle.ROWS;
            cells[x][y] = OBSTACLES[rng.random(OBSTACLES.length)];
            // Не оставляем изолированных клеток даже для высадки после полёта.
            if (reachable(0, 0, new boolean[Battle.COLS][Battle.ROWS]) == grass - 1) {
                grass--;
                remaining--;
            } else {
                cells[x][y] = Terrain.GRASS;
            }
        }
    }

    public Terrain at(int x, int y) {
        return cells[x][y];
    }

    boolean passable(int x, int y) {
        return x >= 0 && y >= 0 && x < Battle.COLS && y < Battle.ROWS && cells[x][y] == Terrain.GRASS;
    }

    private int reachable(int x, int y, boolean[][] visited) {
        if (!passable(x, y) || visited[x][y]) {
            return 0;
        }
        visited[x][y] = true;
        int count = 1;
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                count += reachable(x + dx, y + dy, visited);
            }
        }
        return count;
    }
}
