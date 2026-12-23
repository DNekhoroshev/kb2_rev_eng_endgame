package core.campaign.malgrimia;

import com.google.gson.Gson;
import com.google.gson.GsonBuilder;
import core.model.AncientMap;
import core.model.Army;
import core.model.Hero;
import core.model.Spell;
import core.model.TroopType;

import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.BitSet;
import java.util.LinkedHashMap;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;

/** Автосохранение похода перед штурмом: JSON без зависимости от внутренних полей модели. */
public final class CampaignSave {
    private static final Gson GSON = new GsonBuilder().setPrettyPrinting().create();

    private CampaignSave() {
    }

    public static final class Dto {
        public long gold;
        public long weeklyIncome;
        public long authority;
        public long tempAuthority;
        public int damageBonus;
        public int magicPower;
        public int mana;
        public int tornadoes;
        public boolean siegeEngine;
        public int spellCapacity;
        public int[] spellCounts;
        public List<int[]> stacks = new ArrayList<>();
        public int[] workers;
        public boolean[] artifacts;
        public boolean[] ritualSpells;

        public List<TroopType> originalTroops = new ArrayList<>();
        public List<TroopType> murlants = new ArrayList<>();
        public boolean trial;
        public int ancientMapParts = -1;
        public long scale;
        public int x;
        public int y;
        public int weeksLeft;
        public int dayPoints;
        public int troopOfWeek;
        public int castleStage;
        public boolean victory;
        public boolean defeat;
        public List<String> seals = new ArrayList<>();
        public List<String> done = new ArrayList<>();
        public List<String> openGates = new ArrayList<>();
        public Map<String, Integer> dwellingStock = new LinkedHashMap<>();
        public int[] tiles;
        public long[] explored;
        public boolean ownsContinentMap;

        public String contractId;
        public int contractCursor = -1;
        public int shipX = -1;
        public int shipY = -1;
        public int shipUnder;
        public boolean aboardShip;
        public Map<String, Integer> townSpells = new LinkedHashMap<>();
        public Map<String, int[]> townWorkers = new LinkedHashMap<>();
        public String marketTown;
        public int[] marketStock;
        public int[] marketBuy;
        public int[] marketSell;
        public int[] convoy = new int[Campaign.GOODS];
        public int[] maxBuy = new int[Campaign.GOODS];
        public int marketSteps;
        public int weekParity = 1;
    }

    public static void write(Path file, CampaignState s) throws IOException {
        if (file.getParent() != null) {
            Files.createDirectories(file.getParent());
        }
        Files.writeString(file, GSON.toJson(toDto(s)), StandardCharsets.UTF_8);
    }

    public static CampaignState read(Path file) throws IOException {
        Dto d = GSON.fromJson(Files.readString(file, StandardCharsets.UTF_8), Dto.class);
        if (d == null) {
            throw new IOException("Пустой автосейв: " + file);
        }
        return fromDto(d);
    }

    public static Dto toDto(CampaignState s) {
        Dto d = new Dto();
        Hero h = s.hero;
        d.gold = h.gold;
        d.weeklyIncome = h.weeklyIncome;
        d.authority = h.authority;
        d.tempAuthority = h.tempAuthority;
        d.damageBonus = h.damageBonus;
        d.magicPower = h.magicPower;
        d.mana = h.mana;
        d.tornadoes = h.tornadoes;
        d.siegeEngine = h.siegeEngine;
        d.spellCapacity = h.spells.capacity();
        Spell[] spells = Spell.values();
        d.spellCounts = new int[spells.length];
        for (Spell sp : spells) {
            d.spellCounts[sp.ordinal()] = h.spells.count(sp);
        }
        for (int i = 0; i < Army.SIZE; i++) {
            Army.Stack st = h.army.get(i);
            if (st != null) {
                d.stacks.add(new int[]{i, st.type(), st.count()});
            }
        }
        d.workers = new int[]{h.workers.carpenters, h.workers.lumberjacks, h.workers.stonecutters, h.workers.diggers};
        d.artifacts = h.inventory.artifacts.clone();
        d.ritualSpells = h.inventory.ritualSpells.clone();

        d.originalTroops = new ArrayList<>(s.originalTroops);
        d.murlants = new ArrayList<>(s.murlants);
        d.trial = s.trial;
        d.ancientMapParts = s.ancientMapParts;
        d.scale = s.scale;
        d.x = s.x;
        d.y = s.y;
        d.weeksLeft = s.weeksLeft;
        d.dayPoints = s.dayPoints;
        d.troopOfWeek = s.troopOfWeek;
        d.castleStage = s.castleStage;
        d.victory = s.victory;
        d.defeat = s.defeat;
        d.seals = new ArrayList<>(s.seals);
        d.done = new ArrayList<>(s.done);
        d.openGates = new ArrayList<>(s.openGates);
        d.dwellingStock = new LinkedHashMap<>(s.dwellingStock);
        d.contractId = s.contractId;
        d.contractCursor = s.contractCursor;
        d.shipX = s.shipX;
        d.shipY = s.shipY;
        d.shipUnder = s.shipUnder;
        d.aboardShip = s.aboardShip;
        d.townSpells = new LinkedHashMap<>(s.townSpells);
        d.townWorkers = new LinkedHashMap<>();
        for (Map.Entry<String, int[]> e : s.townWorkers.entrySet()) {
            d.townWorkers.put(e.getKey(), e.getValue() == null ? null : e.getValue().clone());
        }
        d.marketTown = s.marketTown;
        d.marketStock = s.marketStock == null ? null : s.marketStock.clone();
        d.marketBuy = s.marketBuy == null ? null : s.marketBuy.clone();
        d.marketSell = s.marketSell == null ? null : s.marketSell.clone();
        d.convoy = s.convoy == null ? new int[Campaign.GOODS] : s.convoy.clone();
        d.maxBuy = s.maxBuy == null ? new int[Campaign.GOODS] : s.maxBuy.clone();
        d.marketSteps = s.marketSteps;
        d.weekParity = s.weekParity;
        d.explored = s.explored.toLongArray();
        d.ownsContinentMap = s.ownsContinentMap;
        if (s.tiles != null) {
            d.tiles = new int[s.tiles.length];
            for (int i = 0; i < s.tiles.length; i++) {
                d.tiles[i] = s.tiles[i] & 0xFF;
            }
        }
        return d;
    }

    public static CampaignState fromDto(Dto d) {
        Hero h = new Hero();
        h.gold = d.gold;
        h.weeklyIncome = d.weeklyIncome;
        h.authority = d.authority;
        h.tempAuthority = d.tempAuthority;
        h.damageBonus = d.damageBonus;
        h.magicPower = d.magicPower;
        h.mana = d.mana;
        h.tornadoes = d.tornadoes;
        h.siegeEngine = d.siegeEngine;
        h.spells.setCapacity(d.spellCapacity);
        Spell[] spells = Spell.values();
        if (d.spellCounts != null) {
            for (int i = 0; i < spells.length && i < d.spellCounts.length; i++) {
                h.spells.setCount(spells[i], d.spellCounts[i]);
            }
        }
        if (d.stacks != null) {
            for (int[] st : d.stacks) {
                if (st != null && st.length == 3 && st[0] >= 0 && st[0] < Army.SIZE && st[1] >= 0) {
                    h.army.set(st[0], new Army.Stack(st[1], st[2]));
                }
            }
        }
        if (d.workers != null && d.workers.length == 4) {
            h.workers.carpenters = d.workers[0];
            h.workers.lumberjacks = d.workers[1];
            h.workers.stonecutters = d.workers[2];
            h.workers.diggers = d.workers[3];
        }
        if (d.artifacts != null) {
            System.arraycopy(d.artifacts, 0, h.inventory.artifacts, 0, Math.min(d.artifacts.length, 4));
        }
        if (d.ritualSpells != null) {
            System.arraycopy(d.ritualSpells, 0, h.inventory.ritualSpells, 0, Math.min(d.ritualSpells.length, 8));
        }

        CampaignState s = new CampaignState();
        s.hero = h;
        s.originalTroops = d.originalTroops != null ? new ArrayList<>(d.originalTroops) : new ArrayList<>();
        s.murlants = d.murlants != null ? new ArrayList<>(d.murlants) : new ArrayList<>();
        s.trial = d.trial;
        // До появления окна статуса число частей можно восстановить только для полного похода.
        s.ancientMapParts = d.ancientMapParts < 0 && !d.trial ? AncientMap.TOTAL : d.ancientMapParts;
        s.scale = d.scale;
        s.x = d.x;
        s.y = d.y;
        s.weeksLeft = d.weeksLeft;
        s.dayPoints = d.dayPoints;
        s.troopOfWeek = d.troopOfWeek;
        s.castleStage = d.castleStage;
        s.victory = d.victory;
        s.defeat = d.defeat;
        s.seals = d.seals != null ? new LinkedHashSet<>(d.seals) : new LinkedHashSet<>();
        s.done = d.done != null ? new LinkedHashSet<>(d.done) : new LinkedHashSet<>();
        s.openGates = d.openGates != null ? new LinkedHashSet<>(d.openGates) : new LinkedHashSet<>();
        s.dwellingStock = d.dwellingStock != null ? new LinkedHashMap<>(d.dwellingStock) : new LinkedHashMap<>();
        s.contractId = d.contractId;
        s.contractCursor = d.contractCursor;
        s.shipX = d.shipX;
        s.shipY = d.shipY;
        s.shipUnder = d.shipUnder;
        s.aboardShip = d.aboardShip;
        s.townSpells = d.townSpells != null ? new LinkedHashMap<>(d.townSpells) : new LinkedHashMap<>();
        s.townWorkers = new LinkedHashMap<>();
        if (d.townWorkers != null) {
            for (Map.Entry<String, int[]> e : d.townWorkers.entrySet()) {
                if (e.getValue() != null && e.getValue().length == Campaign.TOWN_WORKER_TYPES) {
                    s.townWorkers.put(e.getKey(), e.getValue().clone());
                }
            }
        }
        s.marketTown = d.marketTown;
        s.marketStock = copyMarket(d.marketStock);
        s.marketBuy = copyMarket(d.marketBuy);
        s.marketSell = copyMarket(d.marketSell);
        s.convoy = d.convoy != null && d.convoy.length == Campaign.GOODS
                ? d.convoy.clone() : new int[Campaign.GOODS];
        s.maxBuy = d.maxBuy != null && d.maxBuy.length == Campaign.GOODS
                ? d.maxBuy.clone() : new int[Campaign.GOODS];
        s.marketSteps = d.marketSteps;
        s.weekParity = d.weekParity;
        if (d.explored != null) {
            s.explored = BitSet.valueOf(d.explored);
        }
        s.ownsContinentMap = d.ownsContinentMap;
        if (d.tiles != null) {
            s.tiles = new byte[d.tiles.length];
            for (int i = 0; i < d.tiles.length; i++) {
                s.tiles[i] = (byte) d.tiles[i];
            }
        }
        return s;
    }

    private static int[] copyMarket(int[] src) {
        return src != null && src.length == Campaign.GOODS ? src.clone() : null;
    }
}
