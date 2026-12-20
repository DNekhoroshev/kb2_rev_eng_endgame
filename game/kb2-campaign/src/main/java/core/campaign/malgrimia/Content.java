package core.campaign.malgrimia;

import com.google.gson.Gson;
import com.google.gson.reflect.TypeToken;
import core.model.TroopType;

import java.io.IOException;
import java.io.InputStream;
import java.io.InputStreamReader;
import java.io.Reader;
import java.io.UncheckedIOException;
import java.nio.charset.StandardCharsets;
import java.util.List;
import java.util.Map;

/** Данные кампании из JSON в ресурсах модуля. */
public record Content(MapData map, Balance balance, List<TroopType> troops) {

    public record Point(int x, int y) {
    }

    public record Effect(String openGate, String grantSeal) {
    }

    /**
     * Объект карты. У городов есть данные [НОВОЕ]: {@code workers} — стартовый запас работников
     * (плотники, лесорубы, землекопы, камнетесы — порядок экрана оригинала), {@code marketSpread} —
     * разброс цен рынка по 7 товарам (20..80). У остальных объектов эти поля {@code null}.
     */
    public record MapObject(String type, String id, int x, int y, String title, int troop, String kind,
                            int authority, int resurrections, List<Effect> onCapture, int[][] cells,
                            int[] workers, int[] marketSpread) {
    }

    public record MapData(String id, int width, int height, Map<String, String> legend, Point start,
                          List<String> rows, List<MapObject> objects) {
    }

    public record Garrison(String title, List<double[]> troops, boolean undin) {
    }

    public record Balance(long minScale, int weeks, double dwellingShare, double bossHpShare, double bossAttackShare,
                          Map<String, Garrison> garrisons) {
    }

    public static Content load() {
        return new Content(read("map.json", MapData.class), read("garrisons.json", Balance.class),
                read("troops.json", new TypeToken<List<TroopType>>() {
                }.getType()));
    }

    private static <T> T read(String name, java.lang.reflect.Type type) {
        String path = "/campaign/malgrimia/" + name;
        try (InputStream in = Content.class.getResourceAsStream(path);
             Reader r = new InputStreamReader(in, StandardCharsets.UTF_8)) {
            return new Gson().fromJson(r, type);
        } catch (IOException e) {
            throw new UncheckedIOException(e);
        }
    }
}
