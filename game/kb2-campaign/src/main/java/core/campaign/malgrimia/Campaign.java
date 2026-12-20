package core.campaign.malgrimia;

import core.legacy.ImportedGame;
import core.legacy.TroopRecords;
import core.model.Ability;
import core.model.Army;
import core.model.Hero;
import core.model.Rng;
import core.model.Spell;
import core.model.TroopCatalog;
import core.model.TroopType;
import core.model.WorldMap;
import core.model.battle.Battle;
import core.model.battle.BattleRule;
import core.model.battle.BattleSettings;

import java.io.IOException;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.LinkedHashMap;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;

/**
 * Поход по Мальгримии: карта, время, работники, найм, крепости и Тёмный замок.
 * Вся игровая логика без LibGDX — пригодна для JUnit.
 */
public final class Campaign {
    public enum Worker { CARPENTER, LUMBERJACK, STONECUTTER, DIGGER }

    public enum Outcome { MOVED, BLOCKED, TOWN, DWELLING, TREASURE, FORTRESS, CASTLE, TRAP, GAME_OVER }

    public record MoveResult(Outcome outcome, String id, String message) {
        public boolean moved() {
            return outcome == Outcome.MOVED;
        }
    }

    public static final int WEEK_DAYS = 200;
    public static final int DESERT_PENALTY = 29;
    public static final int WHIRLPOOL_TIME = 29;
    public static final int TRAPS_VISIBLE_POWER = 20;

    private final CampaignState state;
    private final Content content;
    private final TroopCatalog catalog;
    private final Rng rng;
    private final WorldMap map;
    private final Path autosavePath;
    private final Map<String, Content.MapObject> objectsById = new LinkedHashMap<>();
    private final Map<Long, Content.MapObject> objectsAt = new LinkedHashMap<>();
    private final Map<String, Content.MapObject> gatesById = new LinkedHashMap<>();
    private final List<Content.MapObject> allObjects;
    private String pendingGarrison;
    private String lastMessage = "";

    private Campaign(CampaignState state, Content content, Rng rng, Path autosavePath) {
        this.state = state;
        this.content = content;
        this.rng = rng;
        this.autosavePath = autosavePath;
        this.map = new WorldMap();
        this.allObjects = content.map().objects();
        for (Content.MapObject o : allObjects) {
            objectsById.put(o.type() + ":" + o.id(), o);
            objectsAt.putIfAbsent(key(o.x(), o.y()), o);
            if ("gate".equals(o.type())) {
                gatesById.put(o.id(), o);
            }
        }
        List<TroopType> all = new ArrayList<>(state.originalTroops);
        all.addAll(state.murlants);
        all.addAll(content.troops());
        this.catalog = new TroopCatalog(all);
    }

    // ---------------------------------------------------------------- создание и загрузка

    public static Campaign start(ImportedGame g, Content content, List<TroopType> originalTroops, long seed,
                                 boolean trial, Path autosavePath) {
        List<String> missing = EntryGate.missing(g);
        if (!trial && !missing.isEmpty()) {
            throw new IllegalStateException("Поход на Мальгримию невозможен: " + String.join("; ", missing));
        }
        CampaignState st = new CampaignState();
        st.hero = g.hero();
        st.originalTroops = new ArrayList<>(originalTroops);
        st.murlants = new ArrayList<>(g.murlants());
        st.trial = trial;
        st.scale = Math.max(content.balance().minScale(), st.hero.authority);
        Content.Point start = content.map().start();
        st.x = start.x();
        st.y = start.y();
        st.weeksLeft = content.balance().weeks();
        st.dayPoints = WEEK_DAYS;
        st.troopOfWeek = g.troopOfWeek();
        Campaign c = new Campaign(st, content, Rng.seeded(seed), autosavePath);
        c.buildMapFromContent();
        c.captureLandingCounts();
        c.refreshDwellings();
        return c;
    }

    public static Campaign startWithExe(ImportedGame g, Content content, Path exe, long seed, boolean trial,
                                        Path autosavePath) throws IOException {
        return start(g, content, TroopRecords.fromExe(exe), seed, trial, autosavePath);
    }

    /** Продолжение похода из автосохранения. */
    public static Campaign resume(CampaignState state, Content content, long seed, Path autosavePath) {
        Campaign c = new Campaign(state, content, Rng.seeded(seed), autosavePath);
        if (state.tiles == null || state.tiles.length != WorldMap.SIZE * WorldMap.SIZE) {
            c.buildMapFromContent();
        } else {
            c.loadMapFromState();
            c.overlayObjects();
        }
        return c;
    }

    // ---------------------------------------------------------------- доступ

    public CampaignState state() {
        return state;
    }

    public Hero hero() {
        return state.hero;
    }

    public Content content() {
        return content;
    }

    public TroopCatalog catalog() {
        return catalog;
    }

    public WorldMap map() {
        return map;
    }

    public Rng rng() {
        return rng;
    }

    public String lastMessage() {
        return lastMessage;
    }

    public int x() {
        return state.x;
    }

    public int y() {
        return state.y;
    }

    public int weeksLeft() {
        return state.weeksLeft;
    }

    public int dayPoints() {
        return state.dayPoints;
    }

    public long scale() {
        return state.scale;
    }

    public boolean over() {
        return state.victory || state.defeat;
    }

    public boolean trapsVisible() {
        return state.hero.magicPower >= TRAPS_VISIBLE_POWER;
    }

    public List<Content.MapObject> objects() {
        return allObjects;
    }

    public Content.MapObject object(String type, String id) {
        return objectsById.get(type + ":" + id);
    }

    public Content.MapObject objectAt(int x, int y) {
        return objectsAt.get(key(x, y));
    }

    public int tileAt(int x, int y) {
        return map.get(x, y);
    }

    public boolean isDone(Content.MapObject o) {
        return state.done.contains(doneKey(o));
    }

    /** Особая отметка ловушки «засада» (отдельный id в done). */
    private String doneKey(Content.MapObject o) {
        return o.type() + ":" + o.id();
    }

    private static long key(int x, int y) {
        return (long) x * 1000 + y;
    }

    // ---------------------------------------------------------------- карта

    private void buildMapFromContent() {
        Content.MapData md = content.map();
        int w = md.width();
        int h = md.height();
        byte[] tiles = new byte[WorldMap.SIZE * WorldMap.SIZE];
        for (int y = 0; y < h && y < WorldMap.SIZE; y++) {
            String row = md.rows().get(y);
            for (int x = 0; x < w && x < WorldMap.SIZE; x++) {
                String code = md.legend().get(String.valueOf(row.charAt(x)));
                int value = code == null ? WorldMap.GRASS : Integer.parseInt(code, 16);
                tiles[y * WorldMap.SIZE + x] = (byte) value;
                map.set(x, y, value);
            }
        }
        state.tiles = tiles;
        overlayObjects();
    }

    private void overlayObjects() {
        for (Content.MapObject o : allObjects) {
            int x = o.x();
            int y = o.y();
            switch (o.type()) {
                case "fortress", "castle" -> {
                    for (int dy = -1; dy <= 1; dy++) {
                        for (int dx = -1; dx <= 1; dx++) {
                            setTile(x + dx, y + dy, WorldMap.BLACK_ROCK);
                        }
                    }
                    setTile(x - 1, y, WorldMap.CASTLE_LEFT);
                    setTile(x, y, WorldMap.CASTLE_GATE);
                    setTile(x + 1, y, WorldMap.CASTLE_RIGHT);
                    setTile(x, y + 1, WorldMap.GRASS);
                }
                case "town" -> setTile(x, y, WorldMap.TOWN);
                case "dwelling" -> setTile(x, y, WorldMap.DWELLING);
                case "treasure" -> {
                    if (!isDone(o)) {
                        setTile(x, y, WorldMap.CHEST);
                    }
                }
                default -> {
                }
            }
        }
        for (String id : state.openGates) {
            openGateTiles(id);
        }
    }

    private void loadMapFromState() {
        for (int y = 0; y < WorldMap.SIZE; y++) {
            for (int x = 0; x < WorldMap.SIZE; x++) {
                map.set(x, y, state.tiles[y * WorldMap.SIZE + x] & 0xFF);
            }
        }
    }

    private void setTile(int x, int y, int code) {
        if (!WorldMap.inside(x, y)) {
            return;
        }
        map.set(x, y, code);
        if (state.tiles != null && state.tiles.length == WorldMap.SIZE * WorldMap.SIZE) {
            state.tiles[y * WorldMap.SIZE + x] = (byte) code;
        }
    }

    private void syncAround(int x, int y) {
        for (int dy = -1; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) {
                if (WorldMap.inside(x + dx, y + dy) && state.tiles != null) {
                    state.tiles[(y + dy) * WorldMap.SIZE + (x + dx)] = (byte) map.get(x + dx, y + dy);
                }
            }
        }
    }

    private int stockFor(int troopId) {
        TroopType t = catalog.get(troopId);
        long budget = (long) (content.balance().dwellingShare() * state.scale);
        return (int) Math.max(1, budget / t.hp());
    }

    private void captureLandingCounts() {
        for (Army.Stack s : state.hero.army.stacks()) {
            state.landingCounts.merge(s.type(), s.count(), Integer::sum);
        }
    }

    private void refreshDwellings() {
        for (Content.MapObject o : allObjects) {
            if ("dwelling".equals(o.type())) {
                state.dwellingStock.put(o.id(), stockFor(o.troop()));
            }
        }
    }

    // ---------------------------------------------------------------- время

    private boolean spendStep(int enteredCode) {
        state.dayPoints--;
        if (state.dayPoints <= 0) {
            if (!endWeek()) {
                return false;
            }
        }
        if (isDesert(enteredCode) && !over()) {
            state.dayPoints = Math.max(1, state.dayPoints - DESERT_PENALTY);
        }
        return !over();
    }

    private boolean loseTime(int units) {
        state.dayPoints = Math.max(1, state.dayPoints - units);
        return !over();
    }

    /** Конец недели: доход, мана, жилища, войско недели; при нуле недель — поражение. */
    private boolean endWeek() {
        state.weeksLeft--;
        if (state.weeksLeft <= 0) {
            state.weeksLeft = 0;
            state.defeat = true;
            lastMessage = "Время похода истекло";
            return false;
        }
        state.dayPoints = WEEK_DAYS;
        Hero h = state.hero;
        h.gold += h.weeklyIncome;
        h.mana = h.magicPower;
        h.tempAuthority = 0;
        state.troopOfWeek = rng.random(24);
        refreshDwellings();
        lastMessage = "Новая неделя. Осталось недель: " + state.weeksLeft;
        return true;
    }

    // ---------------------------------------------------------------- движение

    public MoveResult move(int dx, int dy) {
        if (over()) {
            return new MoveResult(Outcome.GAME_OVER, null, lastMessage);
        }
        if (Math.abs(dx) + Math.abs(dy) != 1) {
            return blocked("Ход только в соседнюю клетку");
        }
        int nx = state.x + dx;
        int ny = state.y + dy;
        if (!WorldMap.inside(nx, ny)) {
            return blocked("Край карты");
        }
        int code = tileAt(nx, ny);
        Content.MapObject obj = objectAt(nx, ny);

        if (code == WorldMap.CASTLE_GATE && obj != null) {
            if (dx != 0 || dy != -1) {
                return blocked("Вход в ворота только снизу");
            }
            if ("castle".equals(obj.type())) {
                if (!Seals.complete(state.seals)) {
                    return blocked("Врата Тёмного замка заперты тремя Печатями");
                }
                lastMessage = "Тёмный замок";
                return new MoveResult(Outcome.CASTLE, obj.id(), lastMessage);
            }
            if ("fortress".equals(obj.type())) {
                if (isDone(obj)) {
                    return blocked(obj.title() + " уже взят");
                }
                lastMessage = "Штурм: " + obj.title();
                return new MoveResult(Outcome.FORTRESS, obj.id(), lastMessage);
            }
        }
        if (!isWalkable(code)) {
            return blocked(blockedReason(code));
        }
        state.x = nx;
        state.y = ny;
        if (!spendStep(code)) {
            return new MoveResult(Outcome.GAME_OVER, null, lastMessage);
        }
        if (obj != null) {
            MoveResult res = interact(obj);
            if (res != null) {
                return res;
            }
        }
        lastMessage = "";
        return new MoveResult(Outcome.MOVED, null, "");
    }

    private MoveResult interact(Content.MapObject obj) {
        switch (obj.type()) {
            case "trap" -> {
                return triggerTrap(obj);
            }
            case "treasure" -> {
                if (isDone(obj)) {
                    return null;
                }
                state.done.add(doneKey(obj));
                setTile(obj.x(), obj.y(), WorldMap.GRASS);
                state.hero.authority += obj.authority();
                state.hero.spells.setCount(Spell.RESURRECT,
                        state.hero.spells.count(Spell.RESURRECT) + obj.resurrections());
                lastMessage = "Клад: +" + obj.authority() + " авторитета, +" + obj.resurrections() + " ВОСКРЕШЕНИЯ";
                return new MoveResult(Outcome.TREASURE, obj.id(), lastMessage);
            }
            case "town" -> {
                lastMessage = obj.title();
                return new MoveResult(Outcome.TOWN, obj.id(), lastMessage);
            }
            case "dwelling" -> {
                TroopType t = catalog.get(obj.troop());
                lastMessage = "Жилище: " + t.name() + " (запас " + state.dwellingStock.getOrDefault(obj.id(), 0) + ")";
                return new MoveResult(Outcome.DWELLING, obj.id(), lastMessage);
            }
            default -> {
                return null;
            }
        }
    }

    private MoveResult triggerTrap(Content.MapObject trap) {
        if (isDone(trap)) {
            return null;
        }
        String kind = trap.kind() != null ? trap.kind() : trap.id();
        switch (kind) {
            case "whirlpool" -> {
                state.done.add(doneKey(trap));
                loseTime(WHIRLPOOL_TIME);
                Content.MapObject gate = gatesById.get(Seals.GATE);
                if (gate != null) {
                    state.x = gate.x();
                    state.y = gate.y() + 1;
                }
                lastMessage = "Водоворот уносит к вратам (−" + WHIRLPOOL_TIME + " времени)";
                return new MoveResult(Outcome.TRAP, kind, lastMessage);
            }
            case "ambush" -> {
                lastMessage = "Засада в лабиринте!";
                return new MoveResult(Outcome.TRAP, kind, lastMessage);
            }
            case "rockfall" -> {
                state.done.add(doneKey(trap));
                rockfall();
                lastMessage = "Обвал! Отряды потеряли 5% воинов";
                return new MoveResult(Outcome.TRAP, kind, lastMessage);
            }
            default -> {
                return null;
            }
        }
    }

    private void rockfall() {
        Army army = state.hero.army;
        for (int i = 0; i < Army.SIZE; i++) {
            Army.Stack s = army.get(i);
            if (s == null) {
                continue;
            }
            int loss = (int) Math.floor(s.count() * 0.05);
            if (loss > 0) {
                army.set(i, new Army.Stack(s.type(), s.count() - loss));
            }
        }
    }

    private static boolean isDesert(int code) {
        return code >= 0x20 && code <= 0x2F;
    }

    public static boolean isWalkable(int code) {
        return code == WorldMap.GRASS || code == WorldMap.BRIDGE || isDesert(code)
                || code == WorldMap.TOWN || code == WorldMap.DWELLING || code == WorldMap.CHEST;
    }

    private static String blockedReason(int code) {
        if (code == WorldMap.LOCKED_GATE) {
            return "Врата заперты тремя Печатями";
        }
        if (code == WorldMap.DEEP_WATER) {
            return "Омут: здесь нельзя построить мост";
        }
        if (code == WorldMap.BLACK_ROCK) {
            return "Чёрная скала неприступна";
        }
        if (code >= 0x40 && code <= 0x4F) {
            return "Лес непроходим — нужны лесорубы";
        }
        if (code >= 0x50 && code <= 0x5F) {
            return "Горы непроходимы — нужны камнетесы";
        }
        if (code >= 0x30 && code <= 0x3F) {
            return "Вода — нужны плотники";
        }
        return "Путь закрыт";
    }

    private MoveResult blocked(String reason) {
        lastMessage = reason;
        return new MoveResult(Outcome.BLOCKED, null, reason);
    }

    // ---------------------------------------------------------------- работники

    public int workerCount(Worker w) {
        return switch (w) {
            case CARPENTER -> state.hero.workers.carpenters;
            case LUMBERJACK -> state.hero.workers.lumberjacks;
            case STONECUTTER -> state.hero.workers.stonecutters;
            case DIGGER -> state.hero.workers.diggers;
        };
    }

    private void useOneWorker(Worker w) {
        switch (w) {
            case CARPENTER -> state.hero.workers.carpenters--;
            case LUMBERJACK -> state.hero.workers.lumberjacks--;
            case STONECUTTER -> state.hero.workers.stonecutters--;
            case DIGGER -> state.hero.workers.diggers--;
        }
    }

    /** Применяет работника к соседней клетке в направлении (dx, dy); тратит работника и 1 единицу времени. */
    public boolean useWorker(Worker w, int dx, int dy) {
        if (over() || Math.abs(dx) + Math.abs(dy) != 1) {
            return false;
        }
        if (workerCount(w) <= 0) {
            lastMessage = "Нет свободных работников";
            return false;
        }
        int nx = state.x + dx;
        int ny = state.y + dy;
        if (!WorldMap.inside(nx, ny)) {
            return false;
        }
        int code = tileAt(nx, ny);
        switch (w) {
            case CARPENTER -> {
                if (code == WorldMap.DEEP_WATER) {
                    lastMessage = "Омут: плотники здесь не строят";
                    return false;
                }
                if (!((code >= 0x20 && code <= 0x3F))) {
                    lastMessage = "Плотники строят мост только на воде или пустыне";
                    return false;
                }
                setTile(nx, ny, WorldMap.BRIDGE);
                lastMessage = "Мост построен";
            }
            case LUMBERJACK -> {
                if (code < 0x40 || code > 0x4F) {
                    lastMessage = "Лесорубы работают только с лесом";
                    return false;
                }
                setTile(nx, ny, WorldMap.GRASS);
                map.autotileAround(nx, ny);
                syncAround(nx, ny);
                lastMessage = "Лес вырублен";
            }
            case STONECUTTER -> {
                if (code < 0x50 || code > 0x5F) {
                    lastMessage = "Камнетёсы работают только с горами";
                    return false;
                }
                setTile(nx, ny, WorldMap.GRASS);
                map.autotileAround(nx, ny);
                syncAround(nx, ny);
                lastMessage = "Горы расчищены";
            }
            case DIGGER -> {
                if (code != WorldMap.GRASS) {
                    lastMessage = "Землекопы копают канал только на траве";
                    return false;
                }
                setTile(nx, ny, WorldMap.WATER);
                map.autotileAround(nx, ny);
                syncAround(nx, ny);
                lastMessage = "Канал прорыт";
            }
        }
        useOneWorker(w);
        if (!spendStep(WorldMap.GRASS)) {
            return true;
        }
        return true;
    }

    // ---------------------------------------------------------------- города и жилища

    /** «Пополнить ряды» в городе: докупить имеющиеся в армии отряды до численности на момент высадки. */
    public List<String> townReinforce() {
        List<String> report = new ArrayList<>();
        if (over()) {
            return report;
        }
        Hero h = state.hero;
        Set<Integer> types = new LinkedHashSet<>();
        for (Army.Stack s : h.army.stacks()) {
            if (!catalog.get(s.type()).has(Ability.MURLANT)) {
                types.add(s.type());
            }
        }
        for (int type : types) {
            TroopType t = catalog.get(type);
            int target = state.landingCounts.getOrDefault(type, 0);
            int current = h.army.countOf(type);
            if (target <= current) {
                continue;
            }
            long limit = h.command() / t.hp();
            long room = limit - current;
            if (room <= 0) {
                report.add(t.name() + ": предел авторитета");
                continue;
            }
            int want = (int) Math.min(target - current, room);
            int affordable = t.cost() > 0 ? (int) Math.min(want, h.gold / t.cost()) : want;
            if (affordable <= 0) {
                report.add(t.name() + ": не хватает золота");
                continue;
            }
            long price = (long) affordable * t.cost();
            if (h.army.add(type, affordable)) {
                h.gold -= price;
                report.add(t.name() + ": +" + affordable + " за " + price);
            } else {
                report.add(t.name() + ": нет свободного слота");
            }
        }
        lastMessage = report.isEmpty() ? "Пополнять нечего" : String.join("; ", report);
        return report;
    }

    public int dwellingStock(String dwellingId) {
        return state.dwellingStock.getOrDefault(dwellingId, 0);
    }

    /** Наём в жилище: полная цена, не выше запаса и предела авторитета. */
    public boolean recruit(String dwellingId, int count) {
        if (over() || count <= 0) {
            return false;
        }
        Content.MapObject d = object("dwelling", dwellingId);
        if (d == null) {
            lastMessage = "Нет такого жилища";
            return false;
        }
        TroopType t = catalog.get(d.troop());
        int stock = dwellingStock(dwellingId);
        if (count > stock) {
            lastMessage = "В жилище осталось только " + stock;
            return false;
        }
        long price = (long) count * t.cost();
        Hero h = state.hero;
        if (h.gold < price) {
            lastMessage = "Не хватает золота: нужно " + price;
            return false;
        }
        long limit = h.command() / t.hp();
        if (h.army.countOf(t.id()) + (long) count > limit) {
            lastMessage = "Предел авторитета: не более " + limit + " " + t.name();
            return false;
        }
        boolean hasStack = h.army.countOf(t.id()) > 0;
        if (!hasStack) {
            boolean free = false;
            for (int i = 0; i < Army.SIZE; i++) {
                if (h.army.get(i) == null) {
                    free = true;
                    break;
                }
            }
            if (!free) {
                lastMessage = "Нет свободного слота в армии";
                return false;
            }
        }
        if (!h.army.add(t.id(), count)) {
            lastMessage = "Не удалось разместить отряд";
            return false;
        }
        h.gold -= price;
        state.dwellingStock.put(dwellingId, stock - count);
        lastMessage = "Нанято: " + t.name() + " +" + count + " за " + price;
        return true;
    }

    // ---------------------------------------------------------------- бой и штурмы

    public String pendingGarrison() {
        return pendingGarrison;
    }

    public void saveAutosave() {
        if (autosavePath == null) {
            return;
        }
        try {
            CampaignSave.write(autosavePath, state);
        } catch (IOException e) {
            lastMessage = "Автосохранение не удалось: " + e.getMessage();
        }
    }

    /** Начинает бой с гарнизоном (G1..G4, T1..T3, ambush). Автосохранение пишется до боя. */
    public Battle beginGarrisonBattle(String garrisonId) {
        if (over()) {
            throw new IllegalStateException("Поход уже завершён");
        }
        Content.Garrison g = content.balance().garrisons().get(garrisonId);
        if (g == null) {
            throw new IllegalArgumentException("Нет гарнизона " + garrisonId);
        }
        saveAutosave();
        pendingGarrison = garrisonId;
        List<Battle.Enemy> enemies = Garrisons.build(content, garrisonId, state.scale, catalog);
        List<BattleRule> rules = UndinBoss.hasUndin(content, garrisonId)
                ? List.of(new UndinRule()) : List.of();
        BattleSettings settings = new BattleSettings(state.hero.command(), state.hero.damageBonus,
                state.troopOfWeek, state.hero.magicPower);
        Battle battle = new Battle(state.hero.army, catalog, enemies, settings, state.hero.spells, rules, rng);
        battle.start();
        return battle;
    }

    public Battle beginCastleBattle() {
        if (state.castleStage >= UndinBoss.STAGE_COUNT) {
            return null;
        }
        return beginGarrisonBattle(UndinBoss.stageId(state.castleStage));
    }

    /** Обрабатывает итог боя: добыча, авторитет, Печати, этапы замка или поражение. */
    public void finishBattle(Battle battle) {
        if (pendingGarrison == null) {
            throw new IllegalStateException("Нет начатого боя");
        }
        if (!battle.over()) {
            throw new IllegalStateException("Бой ещё не окончен");
        }
        String gid = pendingGarrison;
        pendingGarrison = null;
        Hero h = state.hero;
        if (battle.state() == Battle.State.LOST) {
            state.defeat = true;
            for (int i = 0; i < Army.SIZE; i++) {
                h.army.set(i, null);
            }
            lastMessage = "Поражение — конец похода";
            return;
        }
        battle.writeBack(h.army);
        long loot = battle.loot();
        h.gold += loot;
        if (gid.startsWith("T")) {
            h.authority += loot / 1000 + rng.random(loot / 500);
            state.castleStage++;
            if (state.castleStage >= UndinBoss.STAGE_COUNT) {
                state.victory = true;
                lastMessage = "Ундин повержен! Мальгримия свободна";
            } else {
                lastMessage = "Стража прорвана. Впереди: " + UndinBoss.stageId(state.castleStage);
            }
        } else if (gid.startsWith("G")) {
            h.authority += loot / 1000 + rng.random(loot / 500);
            Content.MapObject fortress = object("fortress", gid);
            if (fortress != null) {
                state.done.add(doneKey(fortress));
                applyEffects(fortress);
                lastMessage = "Крепость " + fortress.title() + " взята! Добыча: " + loot;
            }
        } else if ("ambush".equals(gid)) {
            h.authority += rng.random(loot / 500);
            Content.MapObject trap = object("trap", "ambush");
            if (trap != null) {
                state.done.add(doneKey(trap));
            }
            lastMessage = "Засада уничтожена. Добыча: " + loot;
        }
    }

    private void applyEffects(Content.MapObject fortress) {
        if (fortress.onCapture() == null) {
            return;
        }
        for (Content.Effect e : fortress.onCapture()) {
            if (e.openGate() != null) {
                openGate(e.openGate());
            }
            if (e.grantSeal() != null) {
                grantSeal(e.grantSeal());
            }
        }
    }

    public void openGate(String gateId) {
        if (!state.openGates.add(gateId)) {
            return;
        }
        openGateTiles(gateId);
    }

    private void openGateTiles(String gateId) {
        Content.MapObject gate = gatesById.get(gateId);
        if (gate == null || gate.cells() == null) {
            return;
        }
        int tile = Seals.GATE.equals(gateId) ? WorldMap.GRASS : WorldMap.BRIDGE;
        for (int[] cell : gate.cells()) {
            setTile(cell[0], cell[1], tile);
        }
    }

    public void grantSeal(String seal) {
        state.seals.add(seal);
        if (Seals.complete(state.seals) && !state.openGates.contains(Seals.GATE)) {
            openGate(Seals.GATE);
        }
    }

    /** Перестановка отрядов между боями Тёмного замка (слоты 0–4 боевые, 5–9 резерв). */
    public boolean swapSlots(int a, int b) {
        if (a < 0 || b < 0 || a >= Army.SIZE || b >= Army.SIZE || a == b || over()) {
            return false;
        }
        state.hero.army.swap(a, b);
        return true;
    }
}
