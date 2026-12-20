package core.legacy;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.List;

/** MAPS.TXT — бланк карт для игрока; из него берутся только названия континентов. */
public final class MapsTxtParser {
    private static final List<String> NAMES = List.of("РАВНОЛЕСЬЕ", "ЗАБОЛОТИЯ", "ТАЙГАНИЯ", "АЛЬПИЯ", "САХАРИЯ");

    private MapsTxtParser() {
    }

    public static List<String> continents(Path file) throws IOException {
        return continents(Files.readString(file, LegacySave.CP866));
    }

    /** Названия континентов из встроенного /legacy/MAPS.TXT. */
    public static List<String> continents() throws IOException {
        return continents(new String(LegacyResources.bytes("MAPS.TXT"), LegacySave.CP866));
    }

    public static List<String> continents(String text) {
        List<String> found = new ArrayList<>(NAMES.stream().filter(text::contains).toList());
        found.sort((a, b) -> Integer.compare(text.indexOf(a), text.indexOf(b)));
        return found;
    }
}
