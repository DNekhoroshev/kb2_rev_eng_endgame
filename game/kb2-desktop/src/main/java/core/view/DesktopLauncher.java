package core.view;

import com.badlogic.gdx.backends.lwjgl3.Lwjgl3Application;
import com.badlogic.gdx.backends.lwjgl3.Lwjgl3ApplicationConfiguration;

import java.nio.file.Path;

/** Точка входа настольной версии (LibGDX + LWJGL3). */
public final class DesktopLauncher {
    private DesktopLauncher() {
    }

    public static void main(String[] args) {
        Lwjgl3ApplicationConfiguration config = new Lwjgl3ApplicationConfiguration();
        config.setTitle("King's Bounty 2: Мальгримия");
        config.setWindowedMode(1280, 700);
        config.setWindowPosition(40, 40);
        config.setResizable(false);
        config.useVsync(true);
        config.setForegroundFPS(60);
        new Lwjgl3Application(new MalgrimiaGame(findSaveDir()), config);
    }

    /** Папка для пользовательских сейвов и автосохранения: -Dkb2.saves=... или ./saves. */
    public static Path findSaveDir() {
        String prop = System.getProperty("kb2.saves");
        if (prop != null && !prop.isBlank()) {
            return Path.of(prop).toAbsolutePath().normalize();
        }
        return Path.of("saves").toAbsolutePath().normalize();
    }
}
