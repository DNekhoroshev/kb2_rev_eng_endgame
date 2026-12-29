package core.campaign.malgrimia;

import core.legacy.ImportedGame;
import core.legacy.TroopRecords;
import core.model.Army;
import core.model.Hero;
import core.model.Rng;
import core.model.Spell;
import core.model.TroopCatalog;
import core.model.TroopType;
import core.model.WeeklyUpkeep;
import core.model.WorldMap;
import core.model.battle.Battle;
import core.model.battle.BattleRule;
import core.model.battle.BattleSettings;

import java.io.IOException;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.LinkedHashMap;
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
    public static final int UNKNOWN_TILE = -1;
    public static final int CONTINENT_MAP_PRICE = 6 * 3000;

    // ---------------------------------------------------------------- город: константы оригинала (§3.5–3.6)

    public static final int SHIP_PRICE = 500;
    public static final int SIEGE_PRICE = 3000;
    /** При золоте меньше этого — «скидка бедным» §3.2: цена = Random(цена mod 65536). */
    public static final int POOR_GOLD = 5001;
    /** Шагов после выхода с рынка, после которых цены обновляются (аналог 0xD4F > 40). */
    public static final int MARKET_REFRESH_STEPS = 40;
    public static final int GOODS = 7;
    public static final int TOWN_WORKER_TYPES = 4;
    public static final String[] GOODS_NAMES = {"ФРУКТЫ", "СПЕЦИИ", "ВИНО", "БАРХАТ", "МЕХА", "ОРУЖИЕ", "ЖЕМЧУГ"};
    /** Базовые цены товаров DS:0A20. */
    public static final int[] GOODS_BASE = {100, 150, 200, 150, 300, 400, 500};
    /** Работники в порядке экрана города: 1) Плотники, 2) Лесорубы, 3) Землекопы, 4) Камнетесы. */
    public static final String[] TOWN_WORKER_NAMES = {"Плотники", "Лесорубы", "Землекопы", "Камнетесы"};
    public static final int[] TOWN_WORKER_PRICES = {500, 500, 800, 800};
    /** Заклинания городов: DS:0BDA[Random(139) div 10] (последний континент, DS:0BE8 = 139). */
    private static final int[] TOWN_SPELL_ORDER = {1, 2, 10, 0, 5, 7, 11, 13, 3, 8, 12, 4, 6, 9};
    /** Цены заклинаний DS:0766 по индексу Spell (DS:D158). */
    public static final int[] SPELL_PRICES = {500, 2000, 1500, 1000, 5000, 1500, 2000, 500, 2000, 3000, 500, 1000, 5000, 3000};

    private static final Worker[] WORKER_BY_INDEX = {
            Worker.CARPENTER, Worker.LUMBERJACK, Worker.DIGGER, Worker.STONECUTTER};

    /** Предложение контракта: замок и его оценка V div 100. */
    public record ContractOffer(String id, String title, int estimate) {
    }

    /** Строка справки о замке: отряд и качественная оценка численности. */
    public record StackInfo(String troop, String qualitative) {
    }

    public record CastleInfo(String title, List<StackInfo> stacks) {
    }

    public record TownSpell(Spell spell, int price) {
    }

    /** Строка рынка: товар, запас города, цена покупки и цена продажи. */
    public record MarketRow(String name, int stock, int buy, int sell) {
    }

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
    private record ActiveBattle(String garrison, Battle battle) {
    }

    private ActiveBattle activeBattle;
    private WeekReport pendingWeek;

    /** Денежные суммы на границе недели, до обработки клетки назначения. */
    public record WeekReport(int weeksLeft, long income, long compensation, long paid, long balance,
                             List<WeeklyUpkeep.Loss> losses) {
    }

    public WeekReport takeWeekReport() {
        WeekReport report = pendingWeek;
        pendingWeek = null;
        return report;
    }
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
        revealViewport();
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
        st.ancientMapParts = g.ancientMap().parts();
        st.scale = Math.max(content.balance().minScale(), st.hero.authority);
        Content.Point start = content.map().start();
        st.x = start.x();
        st.y = start.y();
        st.weeksLeft = content.balance().weeks();
        st.dayPoints = WEEK_DAYS;
        st.troopOfWeek = g.troopOfWeek();
        Campaign c = new Campaign(st, content, Rng.seeded(seed), autosavePath);
        c.buildMapFromContent();
        c.initTowns();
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

    public boolean mapAvailable() {
        return !over() && activeBattle == null && state.castleStage == 0;
    }

    /** Следующий этап по прогрессу. Условия входа в T1 проверяются при штурме. */
    public String nextCastleStage() {
        return over() || activeBattle != null || state.castleStage >= UndinBoss.STAGE_COUNT
                ? null : UndinBoss.stageId(state.castleStage);
    }

    public boolean awaitingReorder() {
        return state.castleStage > 0 && nextCastleStage() != null;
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

    /** FUN_2549_083f: запоминается всё видимое окно, включая углы. */
    private void revealViewport() {
        MapViewport view = MapViewport.at(x(), y());
        for (int y = view.y(); y < view.y() + MapViewport.SIZE; y++) {
            int start = y * WorldMap.SIZE + view.x();
            state.explored.set(start, start + MapViewport.SIZE);
        }
    }

    private void moveTo(int x, int y) {
        state.x = x;
        state.y = y;
        revealViewport();
    }

    public boolean ownsContinentMap() {
        return state.ownsContinentMap;
    }

    public boolean landOwnerPresent() {
        Content.MapObject fort = object("fortress", "G1");
        return fort != null && !isDone(fort);
    }

    /** Аудиенция у Хозяина Земли доступна до захвата G1, даже без осадного орудия. */
    public boolean canVisitLandOwner() {
        Content.MapObject fort = object("fortress", "G1");
        return mapAvailable() && !isAboardShip() && landOwnerPresent()
                && x() == fort.x() && y() == fort.y() + 1;
    }

    /** FUN_15ff_333b и FUN_1968_0430: однократная покупка за полную цену. */
    public boolean buyContinentMap() {
        if (!canVisitLandOwner() || ownsContinentMap()) {
            return false;
        }
        if (hero().gold < CONTINENT_MAP_PRICE) {
            lastMessage = "Не хватает золота для покупки карты";
            return false;
        }
        hero().gold -= CONTINENT_MAP_PRICE;
        state.ownsContinentMap = true;
        lastMessage = "Нажмите M, затем пробел для обзора всей земли.";
        return true;
    }

    /** FUN_1968_4eb2: полная карта лишь временно отключает проверку разведки. */
    public int overviewTile(int x, int y, boolean full) {
        if (!WorldMap.inside(x, y)) {
            return UNKNOWN_TILE;
        }
        return (full && ownsContinentMap()) || state.explored.get(y * WorldMap.SIZE + x)
                ? tileAt(x, y) : UNKNOWN_TILE;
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
        // Открытая переправа при загрузке могла перекрыть стоящий на мосту корабль.
        if (hasShip() && !isAboardShip()) {
            setTile(state.shipX, state.shipY, WorldMap.SHIP);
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
        state.marketSteps++;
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

    /** При нуле недель поход заканчивается до начисления дохода и расчёта содержания. */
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
        WeeklyUpkeep.Result upkeep = WeeklyUpkeep.calculate(h.army, catalog, h.gold + h.weeklyIncome);
        h.mana = h.magicPower;
        h.gold = upkeep.balance();
        for (int slot = 0; slot < Army.SIZE; slot++) {
            h.army.set(slot, upkeep.army().get(slot));
        }
        for (int i = 0; i < state.murlants.size(); i++) {
            TroopType type = state.murlants.get(i);
            Integer weeks = upkeep.lifeWeeks().get(type.id());
            if (weeks != null) {
                TroopType updated = type.withLifeWeeks(weeks);
                state.murlants.set(i, updated);
                catalog.put(updated);
            }
        }
        pendingWeek = new WeekReport(state.weeksLeft, h.weeklyIncome, upkeep.compensation(), upkeep.paid(),
                h.gold, upkeep.losses());
        h.tempAuthority = 0;
        state.troopOfWeek = rng.random(24);
        refreshDwellings();
        // аналог 0xC68: каждый второй конец недели восстанавливает запас работников одному случайному городу
        state.weekParity ^= 1;
        if (state.weekParity != 0) {
            refillWorkers();
        }
        lastMessage = "Новая неделя. Осталось недель: " + state.weeksLeft;
        return true;
    }

    private void refillWorkers() {
        List<Content.MapObject> towns = towns();
        if (towns.isEmpty()) {
            return;
        }
        Content.MapObject town = towns.get((int) rng.random(towns.size()));
        state.townWorkers.put(town.id(), initialWorkers(town.id()));
    }

    private List<Content.MapObject> towns() {
        List<Content.MapObject> out = new ArrayList<>();
        for (Content.MapObject o : allObjects) {
            if ("town".equals(o.type())) {
                out.add(o);
            }
        }
        return out;
    }

    // ---------------------------------------------------------------- движение

    private String assaultObstacle(Content.MapObject gate) {
        if (isAboardShip()) {
            return "Сначала высадитесь на берег";
        }
        if (x() != gate.x() || y() != gate.y() + 1) {
            return "Вход в ворота только снизу";
        }
        if (!state.hero.siegeEngine) {
            return "Вы должны купить стенобитное орудие.";
        }
        if ("castle".equals(gate.type()) && !Seals.complete(state.seals)) {
            return "Врата Тёмного замка заперты тремя Печатями";
        }
        return null;
    }

    public MoveResult move(int dx, int dy) {
        if (over()) {
            return new MoveResult(Outcome.GAME_OVER, null, lastMessage);
        }
        if (!mapAvailable()) {
            return blocked("Сначала завершите бой или штурм");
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

        if (code == WorldMap.SHIP && nx == state.shipX && ny == state.shipY && !isAboardShip()) {
            return boardShip();
        }
        if (isAboardShip() && isNavigableWater(code)) {
            return sailTo(nx, ny);
        }

        if (code == WorldMap.CASTLE_GATE && obj != null) {
            String obstacle = assaultObstacle(obj);
            if (obstacle != null) {
                if ("G1".equals(obj.id()) && canVisitLandOwner()) {
                    return new MoveResult(Outcome.FORTRESS, obj.id(), obstacle);
                }
                return blocked(obstacle);
            }
            if ("castle".equals(obj.type())) {
                lastMessage = "Тёмный замок";
                return new MoveResult(Outcome.CASTLE, obj.id(), lastMessage);
            }
            if ("fortress".equals(obj.type())) {
                if (isDone(obj)) {
                    return blocked(fortressTitle(obj) + " уже взят");
                }
                lastMessage = "Штурм: " + fortressTitle(obj);
                return new MoveResult(Outcome.FORTRESS, obj.id(), lastMessage);
            }
        }
        if (!isWalkable(code)) {
            return blocked(isAboardShip() ? "Здесь корабль пройти не может" : blockedReason(code));
        }
        // В город и жилище герой не входит: открывается диалог, а после его закрытия герой остаётся на месте.
        boolean stays = obj != null && ("town".equals(obj.type()) || "dwelling".equals(obj.type()));
        boolean landing = !stays && isAboardShip();
        if (landing) {
            disembark();
        }
        if (!stays) {
            moveTo(nx, ny);
        }
        if (!spendStep(code)) {
            return new MoveResult(Outcome.GAME_OVER, null, lastMessage);
        }
        if (obj != null) {
            MoveResult res = interact(obj);
            if (res != null) {
                return res;
            }
        }
        lastMessage = landing ? "Вы высадились на берег" : "";
        return new MoveResult(Outcome.MOVED, null, lastMessage);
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
                    moveTo(gate.x(), gate.y() + 1);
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
            return "Вода — нужен корабль или плотники";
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
        if (!mapAvailable() || Math.abs(dx) + Math.abs(dy) != 1) {
            return false;
        }
        if (isAboardShip()) {
            lastMessage = "Сначала высадитесь на берег";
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

    // ---------------------------------------------------------------- город (оригинал §3.5–3.6)

    /** Строки меню города 1..7 как в оригинале (FUN_1968_1cc6). */
    public List<String> townMenu(String townId) {
        if (!mapAvailable()) {
            return List.of();
        }
        TownSpell ts = townSpell(townId);
        List<String> out = new ArrayList<>();
        out.add("1) Заключить контракт");
        out.add(hasShip() ? "2) Отменить корабль." : "2) Купить корабль($" + SHIP_PRICE + ").");
        out.add("3) Спросить о замке");
        out.add("4) Купить волшебство (" + ts.spell().title + " $" + ts.price() + ")");
        out.add("5) Купить стенобитное орудие ($" + SIEGE_PRICE + ")");
        out.add("6) Работники");
        out.add("7) Товар");
        return out;
    }

    /** Назначение заклинаний и стартового запаса работников городам при старте похода. */
    private void initTowns() {
        for (Content.MapObject o : towns()) {
            state.townWorkers.put(o.id(), initialWorkers(o.id()));
            state.townSpells.put(o.id(), rollTownSpell());
        }
    }

    private List<Content.MapObject> castles() {
        List<Content.MapObject> out = new ArrayList<>();
        for (Content.MapObject o : allObjects) {
            if ("fortress".equals(o.type())) {
                out.add(o);
            }
        }
        return out;
    }

    /** Название замка: у крепостей map.json его нет — берём из garrisons.json. */
    private String fortressTitle(Content.MapObject fortress) {
        return fortress.title() != null ? fortress.title() : Garrisons.title(content, fortress.id());
    }

    // --- контракт (FUN_1968_1ab0)

    /** Следующий незахваченный замок в очереди контрактов; {@code null}, если все взяты. */
    public ContractOffer contractOffer() {
        if (!mapAvailable()) {
            return null;
        }
        List<Content.MapObject> castles = castles();
        int n = castles.size();
        for (int step = 1; step <= n; step++) {
            int idx = Math.floorMod(state.contractCursor + step, n);
            Content.MapObject f = castles.get(idx);
            if (isDone(f)) {
                continue;
            }
            state.contractCursor = idx;
            return new ContractOffer(f.id(), fortressTitle(f), (int) (contractValue(f.id()) / 100));
        }
        lastMessage = "Все замки уже взяты";
        return null;
    }

    /** Стоимость гарнизона замка V = Σ count·cost(t) (§3.5: «оценен по контракту» = V div 100). */
    private long contractValue(String fortressId) {
        long v = 0;
        for (Battle.Enemy e : Garrisons.build(content, fortressId, state.scale, catalog)) {
            v += (long) e.count() * e.type().cost();
        }
        return v;
    }

    /** Принять последнее предложенное контрактное предложение (клавиша Y в оригинале). */
    public boolean acceptContract() {
        if (!mapAvailable()) {
            return false;
        }
        List<Content.MapObject> castles = castles();
        if (state.contractCursor < 0 || state.contractCursor >= castles.size()
                || isDone(castles.get(state.contractCursor))) {
            return false;
        }
        Content.MapObject f = castles.get(state.contractCursor);
        state.contractId = f.id();
        lastMessage = "Контракт: взять замок " + fortressTitle(f);
        return true;
    }

    // --- корабль (FUN_1968_10ff, FUN_1968_0d2c, FUN_1968_06d8)

    public boolean hasShip() {
        return state.shipX >= 0 && state.shipY >= 0;
    }

    public boolean isAboardShip() {
        return state.aboardShip;
    }

    /** FUN_1000_14a6: при посадке убираем стоящий корабль, восстанавливая воду или мост. */
    private MoveResult boardShip() {
        setTile(state.shipX, state.shipY, state.shipUnder);
        state.aboardShip = true;
        return moveShip(state.shipX, state.shipY, "Вы сели на корабль");
    }

    private MoveResult sailTo(int nx, int ny) {
        if (!landVisibleFrom(nx, ny)) {
            return blocked("Нельзя терять берег из виду!");
        }
        return moveShip(nx, ny, "");
    }

    private MoveResult moveShip(int x, int y, String message) {
        state.shipX = x;
        state.shipY = y;
        moveTo(x, y);
        if (!spendStep(tileAt(x, y))) {
            return new MoveResult(Outcome.GAME_OVER, null, lastMessage);
        }
        lastMessage = message;
        return new MoveResult(Outcome.MOVED, null, message);
    }

    /** FUN_1968_3988: при высадке оставляем корабль на покидаемой клетке. */
    private void disembark() {
        state.aboardShip = false;
        moorShip(state.x, state.y);
    }

    private void moorShip(int x, int y) {
        state.shipX = x;
        state.shipY = y;
        state.shipUnder = tileAt(x, y);
        setTile(x, y, WorldMap.SHIP);
    }

    private static boolean isNavigableWater(int code) {
        return WorldMap.bank(code) == WorldMap.bank(WorldMap.WATER);
    }

    private static boolean isLand(int code) {
        return !isNavigableWater(code) && code != WorldMap.DEEP_WATER
                && code != WorldMap.BRIDGE && code != WorldMap.SHIP;
    }

    /** [НОВОЕ] Для шага по воде проверяем берег в будущем окне, включая его углы. */
    private boolean landVisibleFrom(int nx, int ny) {
        MapViewport view = MapViewport.at(nx, ny);
        for (int y = view.y(); y < view.y() + MapViewport.SIZE; y++) {
            for (int x = view.x(); x < view.x() + MapViewport.SIZE; x++) {
                if (isLand(tileAt(x, y))) {
                    return true;
                }
            }
        }
        return false;
    }

    /** Купить корабль ($500) у города или отменить его. Пункт меню общий для всех городов. */
    public boolean toggleShip(String townId) {
        if (!mapAvailable()) {
            return false;
        }
        if (isAboardShip()) {
            lastMessage = "Нельзя отменить корабль во время плавания";
            return false;
        }
        if (hasShip()) {
            setTile(state.shipX, state.shipY, state.shipUnder);
            syncAround(state.shipX, state.shipY);
            state.shipX = -1;
            state.shipY = -1;
            state.shipUnder = 0;
            lastMessage = "Корабль отменён";
            return true;
        }
        Content.MapObject town = object("town", townId);
        if (town == null) {
            lastMessage = "Нет такого города";
            return false;
        }
        int[] spot = findShipCell(town.x(), town.y());
        if (spot == null) {
            lastMessage = "Рядом с городом нет воды для корабля";
            return false;
        }
        Hero h = state.hero;
        if (h.gold < SHIP_PRICE) {
            lastMessage = "Не хватает золота: нужно " + SHIP_PRICE;
            return false;
        }
        h.gold -= SHIP_PRICE;
        moorShip(spot[0], spot[1]);
        lastMessage = "Корабль куплен за " + SHIP_PRICE;
        return true;
    }

    /** Скан 3×3 вокруг города как в FUN_1968_10ff: dx снаружи, dy внутри; вода 0x30..0x3F, иначе мост 0x04. */
    private int[] findShipCell(int cx, int cy) {
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                int x = cx + dx;
                int y = cy + dy;
                if (WorldMap.inside(x, y) && isNavigableWater(tileAt(x, y))) {
                    return new int[]{x, y};
                }
            }
        }
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                int x = cx + dx;
                int y = cy + dy;
                if (WorldMap.inside(x, y) && tileAt(x, y) == WorldMap.BRIDGE) {
                    return new int[]{x, y};
                }
            }
        }
        return null;
    }

    // --- справка о замке (FUN_1968_0890)

    /** Качественная оценка численности отряда по порогам FUN_1968_0890: 30 / 100 / 250 / 500. */
    public static String qualitative(int count) {
        if (count < 30) {
            return "Несколько";
        }
        if (count < 100) {
            return "Немного";
        }
        if (count < 250) {
            return "Много";
        }
        if (count < 500) {
            return "Толпа";
        }
        return "Армия";
    }

    /** Случайный незахваченный замок и качественный состав его гарнизона (пункт 3 меню города). */
    public CastleInfo castleInfo() {
        if (!mapAvailable()) {
            return null;
        }
        List<Content.MapObject> free = new ArrayList<>();
        for (Content.MapObject o : castles()) {
            if (!isDone(o)) {
                free.add(o);
            }
        }
        if (free.isEmpty()) {
            lastMessage = "Все замки уже взяты";
            return null;
        }
        Content.MapObject f = free.get((int) rng.random(free.size()));
        List<StackInfo> stacks = new ArrayList<>();
        for (Battle.Enemy e : Garrisons.build(content, f.id(), state.scale, catalog)) {
            stacks.add(new StackInfo(e.type().name(), qualitative(e.count())));
        }
        return new CastleInfo(fortressTitle(f), stacks);
    }

    // --- заклинание города (FUN_1968_1329)

    private int rollTownSpell() {
        return TOWN_SPELL_ORDER[(int) rng.random(139) / 10];
    }

    /** Заклинание города и его цена DS:0766; назначается при старте похода. */
    public TownSpell townSpell(String townId) {
        if (!mapAvailable()) {
            return null;
        }
        Integer idx = state.townSpells.get(townId);
        if (idx == null || idx < 0 || idx >= Spell.values().length) {
            idx = rollTownSpell();
            state.townSpells.put(townId, idx);
        }
        return new TownSpell(Spell.values()[idx], SPELL_PRICES[idx]);
    }

    /** Купить заклинание города: только если в книге есть место (Σ заклинаний &lt; вместимости). */
    public boolean buyTownSpell(String townId) {
        if (!mapAvailable()) {
            return false;
        }
        Hero h = state.hero;
        int total = 0;
        for (Spell sp : Spell.values()) {
            total += h.spells.count(sp);
        }
        if (total >= h.spells.capacity()) {
            lastMessage = "Вы можете еще взять 0 волшебств";
            return false;
        }
        TownSpell ts = townSpell(townId);
        if (h.gold < ts.price()) {
            lastMessage = "Не хватает золота: нужно " + ts.price();
            return false;
        }
        h.gold -= ts.price();
        h.spells.setCount(ts.spell(), h.spells.count(ts.spell()) + 1);
        int left = h.spells.capacity() - (total + 1);
        lastMessage = "Вы можете еще взять " + left + " волшебств:";
        return true;
    }

    // --- стенобитное орудие (FUN_1968_1cc6, клавиша 5)

    public boolean buySiegeEngine() {
        if (!mapAvailable()) {
            return false;
        }
        Hero h = state.hero;
        if (h.siegeEngine) {
            lastMessage = "Стенобитное орудие уже куплено";
            return false;
        }
        if (h.gold < SIEGE_PRICE) {
            lastMessage = "Не хватает золота: нужно " + SIEGE_PRICE;
            return false;
        }
        h.gold -= SIEGE_PRICE;
        h.siegeEngine = true;
        lastMessage = "Куплено стенобитное орудие";
        return true;
    }

    // --- работники города (FUN_1968_0dfa, FUN_1968_066c)

    /** Текущий запас работников города: плотники, лесорубы, землекопы, камнетесы (порядок экрана). */
    public int[] townWorkers(String townId) {
        if (!mapAvailable()) {
            return new int[0];
        }
        int[] stock = state.townWorkers.get(townId);
        if (stock == null || stock.length != TOWN_WORKER_TYPES) {
            stock = initialWorkers(townId);
            state.townWorkers.put(townId, stock);
        }
        return stock;
    }

    private int[] initialWorkers(String townId) {
        Content.MapObject town = object("town", townId);
        if (town != null && town.workers() != null && town.workers().length == TOWN_WORKER_TYPES) {
            return town.workers().clone();
        }
        return new int[TOWN_WORKER_TYPES];
    }

    /** Купля работников: index 0..3 в порядке экрана; при золоте &lt; 5001 — «скидка бедным» §3.2. */
    public boolean buyWorkers(String townId, int index, int qty) {
        if (!mapAvailable() || index < 0 || index >= TOWN_WORKER_TYPES || qty <= 0) {
            return false;
        }
        if (object("town", townId) == null) {
            lastMessage = "Нет такого города";
            return false;
        }
        int[] stock = townWorkers(townId);
        if (qty > stock[index]) {
            lastMessage = "В городе осталось только " + stock[index];
            return false;
        }
        Hero h = state.hero;
        long price = (long) qty * TOWN_WORKER_PRICES[index];
        if (h.gold < POOR_GOLD) {
            price = rng.random(price);
        }
        if (h.gold < price) {
            lastMessage = "Не хватает золота: нужно " + price;
            return false;
        }
        h.gold -= price;
        addWorkers(WORKER_BY_INDEX[index], qty);
        stock[index] -= qty;
        lastMessage = "Куплено: " + TOWN_WORKER_NAMES[index] + " +" + qty + " за " + price;
        return true;
    }

    private void addWorkers(Worker w, int qty) {
        switch (w) {
            case CARPENTER -> state.hero.workers.carpenters += qty;
            case LUMBERJACK -> state.hero.workers.lumberjacks += qty;
            case STONECUTTER -> state.hero.workers.stonecutters += qty;
            case DIGGER -> state.hero.workers.diggers += qty;
        }
    }

    // --- рынок (FUN_1968_1781)

    /**
     * Товары рынка города. Цены генерируются заново, если рынок ещё не открывали, город сменился
     * или после выхода с рынка прошло больше 40 шагов (аналог 0xD4F > 40).
     */
    public List<MarketRow> market(String townId) {
        if (!mapAvailable() || object("town", townId) == null) {
            return List.of();
        }
        boolean stale = state.marketTown == null || !state.marketTown.equals(townId)
                || state.marketStock == null || state.marketBuy == null || state.marketSell == null
                || state.marketStock.length != GOODS || state.marketBuy.length != GOODS
                || state.marketSell.length != GOODS || state.marketSteps > MARKET_REFRESH_STEPS;
        if (stale) {
            generateMarket(townId);
        }
        List<MarketRow> rows = new ArrayList<>();
        for (int g = 0; g < GOODS; g++) {
            rows.add(new MarketRow(GOODS_NAMES[g], state.marketStock[g], state.marketBuy[g], state.marketSell[g]));
        }
        return rows;
    }

    private void generateMarket(String townId) {
        Content.MapObject town = object("town", townId);
        int[] spread = town != null && town.marketSpread() != null && town.marketSpread().length == GOODS
                ? town.marketSpread() : null;
        int[] stock = new int[GOODS];
        int[] buy = new int[GOODS];
        int[] sell = new int[GOODS];
        for (int g = 0; g < GOODS; g++) {
            int s = spread != null ? spread[g] : 40;
            int st = (int) rng.random(100);
            if (st < 20) {
                st = 0;
            }
            int se = GOODS_BASE[g] - (int) rng.random(s);
            int bu = se + (int) rng.random(s);
            stock[g] = st;
            sell[g] = se;
            buy[g] = bu;
        }
        state.marketTown = townId;
        state.marketStock = stock;
        state.marketBuy = buy;
        state.marketSell = sell;
        // цены свежие: пока экран рынка открыт, шагов нет и повторной генерации не будет
        state.marketSteps = 0;
    }

    /** Выход с рынка: сброс счётчика шагов (аналог 0xD4F) и запоминание города (0xD50). */
    public void leaveMarket(String townId) {
        if (!mapAvailable()) {
            return;
        }
        state.marketTown = townId;
        state.marketSteps = 0;
    }

    /** Купля товара g (0..6) на рынке; при золоте &lt; 5001 — «скидка бедным» §3.2. */
    public boolean buyGoods(int g, int qty) {
        if (!mapAvailable() || g < 0 || g >= GOODS || qty <= 0 || state.marketStock == null) {
            return false;
        }
        if (qty > state.marketStock[g]) {
            lastMessage = "В городе осталось только " + state.marketStock[g];
            return false;
        }
        Hero h = state.hero;
        long price = (long) qty * state.marketBuy[g];
        if (h.gold < POOR_GOLD) {
            price = rng.random(price);
        }
        if (h.gold < price) {
            lastMessage = "Не хватает золота: нужно " + price;
            return false;
        }
        h.gold -= price;
        state.marketStock[g] -= qty;
        state.convoy[g] += qty;
        if (state.convoy[g] != 0 && state.maxBuy[g] < state.marketBuy[g]) {
            state.maxBuy[g] = state.marketBuy[g];
        }
        lastMessage = "Куплено: " + GOODS_NAMES[g] + " +" + qty + " за " + price;
        return true;
    }

    /** Продажа товара g из обоза по sell-цене города. */
    public boolean sellGoods(int g, int qty) {
        if (!mapAvailable() || g < 0 || g >= GOODS || qty <= 0 || state.marketSell == null) {
            return false;
        }
        if (qty > state.convoy[g]) {
            lastMessage = "В обозе только " + state.convoy[g];
            return false;
        }
        long income = (long) qty * state.marketSell[g];
        state.hero.gold += income;
        state.convoy[g] -= qty;
        state.marketStock[g] += qty;
        if (state.convoy[g] == 0) {
            state.maxBuy[g] = 0;
        }
        lastMessage = "Продано: " + GOODS_NAMES[g] + " " + qty + " за " + income;
        return true;
    }

    public int dwellingStock(String dwellingId) {
        return state.dwellingStock.getOrDefault(dwellingId, 0);
    }

    /** Строка «Вы можете нанять» в FUN_1968_43a6 учитывает только авторитет и уже нанятых. */
    public long recruitCapacity(TroopType troop) {
        Hero h = state.hero;
        return Math.max(0, h.commandLimit(troop) - h.army.countOf(troop.id()));
    }

    /** Для быстрого найма дополнительно ограничиваем количество запасом и золотом. */
    public int maxRecruit(String dwellingId) {
        Content.MapObject d = object("dwelling", dwellingId);
        if (d == null || !mapAvailable()) {
            return 0;
        }
        TroopType t = catalog.get(d.troop());
        if (!canPlaceTroop(t)) {
            return 0;
        }
        long affordable = t.cost() > 0 ? state.hero.gold / t.cost() : Integer.MAX_VALUE;
        return (int) Math.max(0, Math.min(dwellingStock(dwellingId), Math.min(recruitCapacity(t), affordable)));
    }

    private boolean canPlaceTroop(TroopType troop) {
        for (int i = 0; i < Army.SIZE; i++) {
            Army.Stack stack = state.hero.army.get(i);
            if (stack == null || stack.type() == troop.id()) {
                return true;
            }
        }
        return false;
    }

    /** Наём в жилище: полная цена, не выше запаса и предела авторитета. */
    public boolean recruit(String dwellingId, int count) {
        if (!mapAvailable() || count <= 0) {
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
        if (count > recruitCapacity(t)) {
            lastMessage = "Предел авторитета: не более " + h.commandLimit(t) + " " + t.name();
            return false;
        }
        if (!h.army.add(t.id(), count)) {
            lastMessage = "Нет свободного слота в армии";
            return false;
        }
        h.gold -= price;
        state.dwellingStock.put(dwellingId, stock - count);
        lastMessage = "Нанято: " + t.name() + " +" + count + " за " + price;
        return true;
    }

    // ---------------------------------------------------------------- бой и штурмы

    public String pendingGarrison() {
        return activeBattle == null ? null : activeBattle.garrison();
    }

    public void saveAutosave() {
        if (autosavePath == null || activeBattle != null) {
            return;
        }
        try {
            CampaignSave.write(autosavePath, state);
        } catch (IOException e) {
            lastMessage = "Автосохранение не удалось: " + e.getMessage();
        }
    }

    /** Бой на карте. Этапы Тёмного замка выбирает только сама кампания. */
    public Battle beginGarrisonBattle(String garrisonId) {
        if (!mapAvailable() || List.of(UndinBoss.STAGES).contains(garrisonId)) {
            throw new IllegalStateException("Этот бой сейчас недоступен");
        }
        if (object("fortress", garrisonId) != null && !hero().siegeEngine) {
            throw new IllegalStateException("Вы должны купить стенобитное орудие.");
        }
        return startBattle(garrisonId);
    }

    public Battle beginCastleBattle() {
        String stage = nextCastleStage();
        if (stage == null) {
            throw new IllegalStateException("Штурм сейчас недоступен");
        }
        if (state.castleStage == 0) {
            String obstacle = assaultObstacle(object("castle", "C"));
            if (obstacle != null) {
                throw new IllegalStateException(obstacle);
            }
        }
        return startBattle(stage);
    }

    private Battle startBattle(String garrisonId) {
        Content.Garrison g = content.balance().garrisons().get(garrisonId);
        if (g == null) {
            throw new IllegalArgumentException("Нет гарнизона " + garrisonId);
        }
        List<Battle.Enemy> enemies = Garrisons.build(content, garrisonId, state.scale, catalog);
        List<BattleRule> rules = UndinBoss.hasUndin(content, garrisonId)
                ? List.of(new UndinRule()) : List.of();
        BattleSettings settings = new BattleSettings(state.hero.command(), state.hero.damageBonus,
                state.troopOfWeek, state.hero.magicPower);
        Battle battle = new Battle(state.hero.army, catalog, enemies, settings, state.hero.spells, rules, rng);
        saveAutosave();
        activeBattle = new ActiveBattle(garrisonId, battle);
        battle.start();
        return battle;
    }

    /** Обрабатывает итог боя: добыча, авторитет, Печати, этапы замка или поражение. */
    public void finishBattle(Battle battle) {
        if (activeBattle == null || activeBattle.battle() != battle) {
            throw new IllegalStateException("Результат не относится к текущему бою");
        }
        if (!battle.over()) {
            throw new IllegalStateException("Бой ещё не окончен");
        }
        String gid = activeBattle.garrison();
        activeBattle = null;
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
                String title = fortressTitle(fortress);
                if (gid.equals(state.contractId)) {
                    long bonus = loot / 10;
                    h.gold += bonus;
                    state.contractId = null;
                    lastMessage = "Крепость " + title + " взята! Контракт выполнен: +" + bonus + ". Добыча: " + loot;
                } else {
                    lastMessage = "Крепость " + title + " взята! Добыча: " + loot;
                }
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
        if (!mapAvailable() || !state.openGates.add(gateId)) {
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
        if (!mapAvailable()) {
            return;
        }
        state.seals.add(seal);
        if (Seals.complete(state.seals) && !state.openGates.contains(Seals.GATE)) {
            openGate(Seals.GATE);
        }
    }

    /** Перестановка на карте и между боями Тёмного замка (слоты 0–4 боевые, 5–9 резерв). */
    public boolean swapSlots(int a, int b) {
        if (a < 0 || b < 0 || a >= Army.SIZE || b >= Army.SIZE || a == b || over() || activeBattle != null) {
            return false;
        }
        state.hero.army.swap(a, b);
        return true;
    }
}
