package core.legacy;

import java.io.IOException;
import java.io.InputStream;

/** Доступ к оригинальным файлам KB2, упакованным в resources/legacy модуля. */
public final class LegacyResources {
    private static final String PREFIX = "/legacy/";

    private LegacyResources() {
    }

    public static InputStream open(String name) throws IOException {
        InputStream in = LegacyResources.class.getResourceAsStream(PREFIX + name);
        if (in == null) {
            throw new IOException("В ресурсах нет " + PREFIX + name);
        }
        return in;
    }

    public static byte[] bytes(String name) throws IOException {
        try (InputStream in = open(name)) {
            return in.readAllBytes();
        }
    }

    /** Содержимое ресурса или null, если такого файла нет. */
    public static byte[] bytesOrNull(String name) {
        try (InputStream in = LegacyResources.class.getResourceAsStream(PREFIX + name)) {
            return in == null ? null : in.readAllBytes();
        } catch (IOException e) {
            return null;
        }
    }

    public static boolean exists(String name) {
        return LegacyResources.class.getResource(PREFIX + name) != null;
    }
}
