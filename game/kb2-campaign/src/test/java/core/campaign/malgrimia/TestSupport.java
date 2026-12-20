package core.campaign.malgrimia;

import core.legacy.ImportedGame;
import core.legacy.LegacyResources;
import core.legacy.SaveImporter;
import core.legacy.TroopRecords;
import core.model.Army;
import core.model.TroopCatalog;
import core.model.TroopType;

import java.io.IOException;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.List;

final class TestSupport {
    private TestSupport() {
    }

    static ImportedGame dima() throws IOException {
        return SaveImporter.load(LegacyResources.bytes("TESTSAVE.KB2"));
    }

    static List<TroopType> originalTroops() throws IOException {
        return TroopRecords.load();
    }

    static TroopCatalog catalog(Content content, ImportedGame g) throws IOException {
        TroopCatalog cat = new TroopCatalog(originalTroops());
        cat.putAll(g.murlants());
        cat.putAll(content.troops());
        return cat;
    }

    /** Герой «максимальной» готовности из docs/malgrimia_design.md §4.5. */
    static Campaign strongCampaign(Content content, long seed, Path autosave, boolean trial) throws IOException {
        ImportedGame g = dima();
        List<TroopType> orig = originalTroops();
        TroopCatalog cat = new TroopCatalog(orig);
        cat.putAll(g.murlants());
        cat.putAll(content.troops());
        long authority = 60_000;
        g.hero().authority = authority;
        g.hero().gold = 10_000_000;
        g.hero().damageBonus = 1500;
        for (int i = 0; i < Army.SIZE; i++) {
            g.hero().army.set(i, null);
        }
        int[] types = {23, 24, 20, 21, 22, 18, 19, 16, 17, 10};
        for (int i = 0; i < types.length; i++) {
            TroopType t = cat.get(types[i]);
            int count = (int) Math.max(1, (long) (authority * 0.95) / t.hp());
            g.hero().army.set(i, new Army.Stack(types[i], count));
        }
        return Campaign.start(g, content, orig, seed, trial, autosave);
    }

    static List<int[]> snapshot(CampaignState s) {
        List<int[]> out = new ArrayList<>();
        out.add(new int[]{s.x, s.y, s.weeksLeft, s.dayPoints, s.castleStage});
        return out;
    }
}
