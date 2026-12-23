package core.view;

import com.badlogic.gdx.ApplicationAdapter;
import com.badlogic.gdx.Gdx;
import com.badlogic.gdx.Input;
import com.badlogic.gdx.graphics.OrthographicCamera;
import com.badlogic.gdx.graphics.Pixmap;
import com.badlogic.gdx.graphics.Texture;
import com.badlogic.gdx.graphics.g2d.SpriteBatch;
import com.badlogic.gdx.utils.ScreenUtils;
import core.campaign.malgrimia.Campaign;
import core.campaign.malgrimia.CampaignSave;
import core.campaign.malgrimia.CampaignState;
import core.campaign.malgrimia.Content;
import core.campaign.malgrimia.EntryGate;
import core.campaign.malgrimia.Garrisons;
import core.campaign.malgrimia.MapViewport;
import core.legacy.ImportedGame;
import core.legacy.LegacyResources;
import core.legacy.SaveImporter;
import core.legacy.TroopRecords;
import core.model.Army;
import core.model.Hero;
import core.model.Spell;
import core.model.TroopType;
import core.model.WeeklyUpkeep;
import core.model.WorldMap;
import core.model.battle.Battle;
import core.model.battle.BattleStack;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.Comparator;
import java.util.List;
import java.util.stream.Stream;

/** Игровой цикл: старт/импорт сейва -> карта Мальгримии -> пошаговый бой -> победа/поражение. */
public final class MalgrimiaGame extends ApplicationAdapter {
    private enum View { START, MAP, BATTLE, VICTORY, DEFEAT }

    private enum Dialog { NONE, HERO_STATUS, CONTINENT_MAP, TOWN, DWELLING, CONFIRM_FORTRESS, CONFIRM_AMBUSH, RETREAT, REORDER }

    /** Экраны диалога города (меню 1..7 и подэкраны оригинала). */
    private enum TownScreen { MENU, CONTRACT, CASTLE, WORKERS, MARKET, QUANTITY }

    private enum QuantityKind { WORKER, BUY_GOOD, SELL_GOOD }

    private record SaveEntry(String name, ImportedGame game, String error, List<String> missing) {
    }

    private final Path saveDir;
    private Assets assets;
    private Canvas canvas;
    private Pixmap pixmap;
    private Texture texture;
    private SpriteBatch batch;
    private OrthographicCamera camera;

    private Content content;
    private List<TroopType> originalTroops;
    private Path autosavePath;
    private Campaign campaign;
    private Campaign.WeekReport weekReport;
    private Battle battle;
    private View view = View.START;
    private Dialog dialog = Dialog.NONE;
    private boolean showFullMap;
    private String dialogId;
    private String statusMessage = "";
    private TownScreen townScreen = TownScreen.MENU;
    private Campaign.ContractOffer townOffer;
    private Campaign.CastleInfo townCastle;
    private boolean marketSell;
    private QuantityKind quantityKind;
    private int quantityIndex;
    private TownScreen quantityReturn = TownScreen.MENU;
    private String quantityInput = "";
    private final List<SaveEntry> saves = new ArrayList<>();
    private int saveIndex;
    private Campaign.Worker pendingWorker;

    private int battleMode;
    private int cursorX;
    private int cursorY;
    private Spell pendingSpell;
    private BattleStack spellTarget;
    private final List<Spell> spellList = new ArrayList<>();
    private int spellIndex;
    private int reorderSel;
    private int reorderMark = -1;

    public MalgrimiaGame(Path saveDir) {
        this.saveDir = saveDir;
    }

    @Override
    public void create() {
        try {
            assets = new Assets();
            content = Content.load();
            originalTroops = TroopRecords.load();
        } catch (IOException e) {
            throw new IllegalStateException("Не удалось загрузить встроенные ресурсы: " + e.getMessage(), e);
        }
        canvas = new Canvas(assets.font());
        autosavePath = saveDir.resolve("autosave.json");
        pixmap = new Pixmap(Canvas.W, Canvas.H, Pixmap.Format.RGBA8888);
        texture = new Texture(pixmap);
        texture.setFilter(Texture.TextureFilter.Nearest, Texture.TextureFilter.Nearest);
        batch = new SpriteBatch();
        camera = new OrthographicCamera(Canvas.W, Canvas.H);
        camera.position.set(Canvas.W / 2f, Canvas.H / 2f, 0);
        camera.update();
        refreshSaves();
    }

    @Override
    public void render() {
        handleInput();
        switch (view) {
            case START -> drawStart();
            case MAP -> drawMap();
            case BATTLE -> drawBattle();
            case VICTORY -> drawEnd(true);
            case DEFEAT -> drawEnd(false);
        }
        canvas.present(pixmap);
        texture.draw(pixmap, 0, 0);
        ScreenUtils.clear(0, 0, 0, 1);
        camera.update();
        batch.setProjectionMatrix(camera.combined);
        batch.begin();
        batch.draw(texture, 0, 0, Canvas.W, Canvas.H);
        batch.end();
    }

    @Override
    public void dispose() {
        if (batch != null) {
            batch.dispose();
        }
        if (texture != null) {
            texture.dispose();
        }
        if (pixmap != null) {
            pixmap.dispose();
        }
    }

    // ---------------------------------------------------------------- сохранения

    private void refreshSaves() {
        saves.clear();
        byte[] bundled = LegacyResources.bytesOrNull("TESTSAVE.KB2");
        if (bundled != null) {
            try {
                ImportedGame g = SaveImporter.load(bundled);
                saves.add(new SaveEntry("TESTSAVE.KB2 (встроенный)", g, null, EntryGate.missing(g)));
            } catch (RuntimeException e) {
                saves.add(new SaveEntry("TESTSAVE.KB2 (встроенный)", null, e.getMessage(), List.of()));
            }
        }
        List<Path> files = new ArrayList<>();
        if (Files.isDirectory(saveDir)) {
            try (Stream<Path> stream = Files.list(saveDir)) {
                stream.filter(Files::isRegularFile)
                        .filter(p -> {
                            String n = p.getFileName().toString().toUpperCase();
                            return n.endsWith(".KB2") || n.equals("KB2.DAT");
                        })
                        .sorted(Comparator.comparing(p -> p.getFileName().toString()))
                        .forEach(files::add);
            } catch (IOException ignored) {
                // список останется без внешних сейвов — покажем встроенный
            }
        }
        for (Path file : files) {
            String name = file.getFileName().toString();
            try {
                ImportedGame g = SaveImporter.load(file);
                saves.add(new SaveEntry(name, g, null, EntryGate.missing(g)));
            } catch (IOException | RuntimeException e) {
                saves.add(new SaveEntry(name, null, e.getMessage(), List.of()));
            }
        }
        if (saveIndex >= saves.size()) {
            saveIndex = 0;
        }
    }

    private void startSelected() {
        if (saves.isEmpty()) {
            statusMessage = "Нет файлов сейвов";
            return;
        }
        SaveEntry e = saves.get(saveIndex);
        if (e.game == null) {
            statusMessage = "Ошибка импорта: " + e.error;
            return;
        }
        boolean trial = !e.missing.isEmpty();
        try {
            campaign = Campaign.start(e.game, content, originalTroops, System.nanoTime(), trial, autosavePath);
        } catch (RuntimeException ex) {
            statusMessage = "Не удалось начать поход: " + ex.getMessage();
            return;
        }
        view = View.MAP;
        dialog = Dialog.NONE;
        pendingWorker = null;
        statusMessage = trial ? "Пробный поход: условие настоящего похода не выполнено"
                : "Поход на Мальгримию начат. Удачи!";
    }

    private void resumeAutosave() {
        if (!Files.isRegularFile(autosavePath)) {
            statusMessage = "Автосохранение не найдено";
            return;
        }
        try {
            CampaignState st = CampaignSave.read(autosavePath);
            campaign = Campaign.resume(st, content, System.nanoTime(), autosavePath);
            statusMessage = "Поход продолжен из автосохранения";
            showCampaignState();
        } catch (IOException | RuntimeException ex) {
            statusMessage = "Не удалось прочитать автосохранение: " + ex.getMessage();
        }
    }

    // ---------------------------------------------------------------- ввод

    private static boolean key(int keycode) {
        return Gdx.input.isKeyJustPressed(keycode);
    }

    private void handleInput() {
        if (weekReport != null) {
            if (key(Input.Keys.ENTER)) {
                weekReport = null;
            }
            return;
        }
        switch (view) {
            case START -> handleStartInput();
            case MAP -> {
                handleMapInput();
                weekReport = campaign.takeWeekReport();
            }
            case BATTLE -> handleBattleInput();
            case VICTORY, DEFEAT -> {
                if (key(Input.Keys.ENTER) || key(Input.Keys.ESCAPE)) {
                    view = View.START;
                    statusMessage = "";
                    refreshSaves();
                }
            }
        }
    }

    private void handleStartInput() {
        if (key(Input.Keys.ESCAPE)) {
            Gdx.app.exit();
            return;
        }
        if (key(Input.Keys.R)) {
            resumeAutosave();
            return;
        }
        if (saves.isEmpty()) {
            return;
        }
        if (key(Input.Keys.UP)) {
            saveIndex = (saveIndex - 1 + saves.size()) % saves.size();
        }
        if (key(Input.Keys.DOWN)) {
            saveIndex = (saveIndex + 1) % saves.size();
        }
        if (key(Input.Keys.ENTER)) {
            startSelected();
        }
    }

    private void handleMapInput() {
        if (dialog != Dialog.NONE) {
            handleDialogInput();
            return;
        }
        if (campaign.over()) {
            view = campaign.state().victory ? View.VICTORY : View.DEFEAT;
            return;
        }
        if (pendingWorker != null) {
            handleWorkerInput();
            return;
        }
        if (key(Input.Keys.UP)) {
            moveHero(0, -1);
        } else if (key(Input.Keys.DOWN)) {
            moveHero(0, 1);
        } else if (key(Input.Keys.LEFT)) {
            moveHero(-1, 0);
        } else if (key(Input.Keys.RIGHT)) {
            moveHero(1, 0);
        } else if (key(Input.Keys.C)) {
            selectWorker(Campaign.Worker.CARPENTER);
        } else if (key(Input.Keys.L)) {
            selectWorker(Campaign.Worker.LUMBERJACK);
        } else if (key(Input.Keys.S)) {
            selectWorker(Campaign.Worker.STONECUTTER);
        } else if (key(Input.Keys.D)) {
            selectWorker(Campaign.Worker.DIGGER);
        } else if (key(Input.Keys.M)) {
            dialog = Dialog.CONTINENT_MAP;
            showFullMap = false;
        } else if (key(Input.Keys.V)) {
            dialog = Dialog.HERO_STATUS;
        } else if (key(Input.Keys.F5)) {
            campaign.saveAutosave();
            statusMessage = "Поход сохранён";
        } else if (key(Input.Keys.ESCAPE)) {
            view = View.START;
            statusMessage = "";
            refreshSaves();
        }
    }

    private void selectWorker(Campaign.Worker w) {
        if (campaign.isAboardShip()) {
            statusMessage = "Сначала высадитесь на берег";
            return;
        }
        if (campaign.workerCount(w) <= 0) {
            statusMessage = "Нет свободных работников: " + workerName(w);
            return;
        }
        pendingWorker = w;
        statusMessage = workerName(w) + ": выберите направление стрелками (Esc — отмена)";
    }

    private static String workerName(Campaign.Worker w) {
        return switch (w) {
            case CARPENTER -> "Плотники";
            case LUMBERJACK -> "Лесорубы";
            case STONECUTTER -> "Камнетёсы";
            case DIGGER -> "Землекопы";
        };
    }

    private void handleWorkerInput() {
        if (key(Input.Keys.ESCAPE)) {
            pendingWorker = null;
            statusMessage = "";
            return;
        }
        int dx = 0;
        int dy = 0;
        if (key(Input.Keys.UP)) {
            dy = -1;
        } else if (key(Input.Keys.DOWN)) {
            dy = 1;
        } else if (key(Input.Keys.LEFT)) {
            dx = -1;
        } else if (key(Input.Keys.RIGHT)) {
            dx = 1;
        }
        if (dx == 0 && dy == 0) {
            return;
        }
        Campaign.Worker w = pendingWorker;
        pendingWorker = null;
        campaign.useWorker(w, dx, dy);
        statusMessage = campaign.lastMessage();
        if (campaign.over()) {
            view = campaign.state().victory ? View.VICTORY : View.DEFEAT;
        }
    }

    private void moveHero(int dx, int dy) {
        Campaign.MoveResult r = campaign.move(dx, dy);
        statusMessage = r.message() == null ? "" : r.message();
        if (r.outcome() == Campaign.Outcome.GAME_OVER) {
            view = campaign.state().victory ? View.VICTORY : View.DEFEAT;
            return;
        }
        switch (r.outcome()) {
            case TOWN -> {
                dialog = Dialog.TOWN;
                dialogId = r.id();
                townScreen = TownScreen.MENU;
                statusMessage = "";
            }
            case DWELLING -> {
                dialog = Dialog.DWELLING;
                dialogId = r.id();
            }
            case FORTRESS -> {
                dialog = Dialog.CONFIRM_FORTRESS;
                dialogId = r.id();
                statusMessage = "";
            }
            case CASTLE -> startCastleBattle();
            case TRAP -> {
                if ("ambush".equals(r.id())) {
                    dialog = Dialog.CONFIRM_AMBUSH;
                    dialogId = "ambush";
                }
            }
            default -> {
            }
        }
        if (campaign.over()) {
            view = campaign.state().victory ? View.VICTORY : View.DEFEAT;
        }
    }

    private void handleDialogInput() {
        switch (dialog) {
            case HERO_STATUS -> {
                if (key(Input.Keys.ANY_KEY)) {
                    dialog = Dialog.NONE;
                }
            }
            case CONTINENT_MAP -> {
                if (key(Input.Keys.ESCAPE)) {
                    dialog = Dialog.NONE;
                } else if (key(Input.Keys.SPACE) && campaign.ownsContinentMap()) {
                    showFullMap = !showFullMap;
                }
            }
            case TOWN -> handleTownInput();
            case DWELLING -> {
                if (key(Input.Keys.ESCAPE)) {
                    dialog = Dialog.NONE;
                } else if (key(Input.Keys.ENTER)) {
                    campaign.recruit(dialogId, 1);
                    statusMessage = campaign.lastMessage();
                } else if (key(Input.Keys.M)) {
                    recruitMax(dialogId);
                }
            }
            case CONFIRM_FORTRESS -> {
                if (campaign.canVisitLandOwner() && !campaign.ownsContinentMap()
                        && (key(Input.Keys.NUM_1) || key(Input.Keys.NUMPAD_1))) {
                    campaign.buyContinentMap();
                    statusMessage = campaign.lastMessage();
                } else if (key(Input.Keys.ENTER) && campaign.hero().siegeEngine) {
                    String id = dialogId;
                    dialog = Dialog.NONE;
                    startGarrison(id);
                } else if (key(Input.Keys.ESCAPE)) {
                    dialog = Dialog.NONE;
                    statusMessage = campaign.canVisitLandOwner() && campaign.ownsContinentMap()
                            ? "M - карта, пробел - сменить вид" : "Штурм отменён";
                }
            }
            case CONFIRM_AMBUSH -> {
                if (key(Input.Keys.ENTER)) {
                    dialog = Dialog.NONE;
                    startGarrison("ambush");
                } else if (key(Input.Keys.ESCAPE)) {
                    dialog = Dialog.NONE;
                    statusMessage = "Вы отошли от засады";
                }
            }
            case REORDER -> {
                if (key(Input.Keys.UP) || key(Input.Keys.LEFT)) {
                    reorderSel = (reorderSel + Army.SIZE - 1) % Army.SIZE;
                } else if (key(Input.Keys.DOWN) || key(Input.Keys.RIGHT)) {
                    reorderSel = (reorderSel + 1) % Army.SIZE;
                } else if (key(Input.Keys.SPACE)) {
                    if (reorderMark < 0) {
                        reorderMark = reorderSel;
                    } else {
                        campaign.swapSlots(reorderMark, reorderSel);
                        reorderMark = -1;
                    }
                } else if (key(Input.Keys.ENTER) || key(Input.Keys.C)) {
                    startCastleBattle();
                } else if (key(Input.Keys.ESCAPE)) {
                    reorderMark = -1;
                }
            }
            default -> dialog = Dialog.NONE;
        }
    }

    // ---------------------------------------------------------------- город: ввод (меню 1..7)

    /** Цифра 0..9 с верхнего ряда или цифрового блока; -1 — не нажата. */
    private static int digitPressed() {
        int[][] keys = {
                {Input.Keys.NUM_0, Input.Keys.NUMPAD_0, 0},
                {Input.Keys.NUM_1, Input.Keys.NUMPAD_1, 1},
                {Input.Keys.NUM_2, Input.Keys.NUMPAD_2, 2},
                {Input.Keys.NUM_3, Input.Keys.NUMPAD_3, 3},
                {Input.Keys.NUM_4, Input.Keys.NUMPAD_4, 4},
                {Input.Keys.NUM_5, Input.Keys.NUMPAD_5, 5},
                {Input.Keys.NUM_6, Input.Keys.NUMPAD_6, 6},
                {Input.Keys.NUM_7, Input.Keys.NUMPAD_7, 7},
                {Input.Keys.NUM_8, Input.Keys.NUMPAD_8, 8},
                {Input.Keys.NUM_9, Input.Keys.NUMPAD_9, 9},
        };
        for (int[] k : keys) {
            if (key(k[0]) || key(k[1])) {
                return k[2];
            }
        }
        return -1;
    }

    private void handleTownInput() {
        int digit = digitPressed();
        switch (townScreen) {
            case MENU -> {
                if (digit >= 1 && digit <= 7) {
                    townMenuAction(digit);
                } else if (key(Input.Keys.ESCAPE)) {
                    closeTown();
                }
            }
            case CONTRACT -> {
                if (key(Input.Keys.Y)) {
                    campaign.acceptContract();
                    statusMessage = campaign.lastMessage();
                    townScreen = TownScreen.MENU;
                } else if (key(Input.Keys.N) || key(Input.Keys.ESCAPE)) {
                    statusMessage = "";
                    townScreen = TownScreen.MENU;
                }
            }
            case CASTLE -> {
                if (key(Input.Keys.ESCAPE) || key(Input.Keys.ENTER) || key(Input.Keys.SPACE)) {
                    townScreen = TownScreen.MENU;
                }
            }
            case WORKERS -> {
                if (digit >= 1 && digit <= Campaign.TOWN_WORKER_TYPES) {
                    openQuantity(QuantityKind.WORKER, digit - 1, TownScreen.WORKERS);
                } else if (key(Input.Keys.ESCAPE)) {
                    statusMessage = "";
                    townScreen = TownScreen.MENU;
                }
            }
            case MARKET -> {
                if (key(Input.Keys.TAB)) {
                    marketSell = !marketSell;
                } else if (digit >= 1 && digit <= Campaign.GOODS) {
                    openQuantity(marketSell ? QuantityKind.SELL_GOOD : QuantityKind.BUY_GOOD, digit - 1,
                            TownScreen.MARKET);
                } else if (key(Input.Keys.ESCAPE)) {
                    campaign.leaveMarket(dialogId);
                    statusMessage = "";
                    townScreen = TownScreen.MENU;
                }
            }
            case QUANTITY -> handleQuantityInput(digit);
        }
    }

    private void townMenuAction(int item) {
        statusMessage = "";
        switch (item) {
            case 1 -> {
                townOffer = campaign.contractOffer();
                if (townOffer == null) {
                    statusMessage = campaign.lastMessage();
                } else {
                    townScreen = TownScreen.CONTRACT;
                }
            }
            case 2 -> {
                campaign.toggleShip(dialogId);
                statusMessage = campaign.lastMessage();
            }
            case 3 -> {
                townCastle = campaign.castleInfo();
                if (townCastle == null) {
                    statusMessage = campaign.lastMessage();
                } else {
                    townScreen = TownScreen.CASTLE;
                }
            }
            case 4 -> {
                campaign.buyTownSpell(dialogId);
                statusMessage = campaign.lastMessage();
            }
            case 5 -> {
                campaign.buySiegeEngine();
                statusMessage = campaign.lastMessage();
            }
            case 6 -> townScreen = TownScreen.WORKERS;
            case 7 -> {
                campaign.market(dialogId);
                marketSell = false;
                townScreen = TownScreen.MARKET;
            }
            default -> {
            }
        }
    }

    private void closeTown() {
        dialog = Dialog.NONE;
        townScreen = TownScreen.MENU;
        statusMessage = "";
    }

    private void openQuantity(QuantityKind kind, int index, TownScreen returnTo) {
        quantityKind = kind;
        quantityIndex = index;
        quantityReturn = returnTo;
        quantityInput = "";
        statusMessage = "";
        townScreen = TownScreen.QUANTITY;
    }

    private void handleQuantityInput(int digit) {
        if (key(Input.Keys.ESCAPE)) {
            quantityInput = "";
            townScreen = quantityReturn;
            return;
        }
        if (key(Input.Keys.BACKSPACE)) {
            if (!quantityInput.isEmpty()) {
                quantityInput = quantityInput.substring(0, quantityInput.length() - 1);
            }
            return;
        }
        if (key(Input.Keys.ENTER)) {
            if (quantityInput.isEmpty()) {
                townScreen = quantityReturn;
                return;
            }
            int qty = Integer.parseInt(quantityInput);
            if (quantityKind == QuantityKind.WORKER) {
                campaign.buyWorkers(dialogId, quantityIndex, qty);
            } else if (quantityKind == QuantityKind.BUY_GOOD) {
                campaign.buyGoods(quantityIndex, qty);
            } else {
                campaign.sellGoods(quantityIndex, qty);
            }
            statusMessage = campaign.lastMessage();
            quantityInput = "";
            townScreen = quantityReturn;
            return;
        }
        if (digit >= 0 && quantityInput.length() < 4 && !(quantityInput.isEmpty() && digit == 0)) {
            quantityInput += digit;
        }
    }

    private void recruitMax(String dwellingId) {
        Content.MapObject d = campaign.object("dwelling", dwellingId);
        if (d == null) {
            return;
        }
        TroopType t = campaign.catalog().get(d.troop());
        Hero h = campaign.hero();
        long limit = h.command() / t.hp();
        long room = limit - h.army.countOf(t.id());
        long afford = t.cost() > 0 ? h.gold / t.cost() : Integer.MAX_VALUE;
        int max = (int) Math.max(0, Math.min(campaign.dwellingStock(dwellingId), Math.min(room, afford)));
        if (max <= 0) {
            statusMessage = "Нанять нельзя: запас, золото или предел авторитета";
            return;
        }
        campaign.recruit(dwellingId, max);
        statusMessage = campaign.lastMessage();
    }

    // ---------------------------------------------------------------- бой: переходы

    private void startGarrison(String id) {
        Battle b = campaign.beginGarrisonBattle(id);
        setupBattle(b);
    }

    private void startCastleBattle() {
        setupBattle(campaign.beginCastleBattle());
    }

    private void setupBattle(Battle b) {
        battle = b;
        battleMode = 0;
        pendingSpell = null;
        spellTarget = null;
        spellList.clear();
        dialog = Dialog.NONE;
        view = View.BATTLE;
        cursorX = 0;
        cursorY = 0;
        statusMessage = campaign.lastMessage();
        checkBattleEnd();
    }

    private void checkBattleEnd() {
        if (battle == null || !battle.over()) {
            return;
        }
        campaign.finishBattle(battle);
        statusMessage = campaign.lastMessage();
        showCampaignState();
    }

    /** Общий переход после боя и загрузки предбоевого сохранения. */
    private void showCampaignState() {
        battle = null;
        battleMode = 0;
        pendingSpell = null;
        spellTarget = null;
        pendingWorker = null;
        dialogId = null;
        dialog = Dialog.NONE;
        if (campaign.state().defeat) {
            view = View.DEFEAT;
        } else if (campaign.state().victory) {
            view = View.VICTORY;
        } else if (campaign.awaitingReorder()) {
            view = View.MAP;
            dialog = Dialog.REORDER;
            reorderSel = 0;
            reorderMark = -1;
        } else {
            view = View.MAP;
        }
    }

    // ---------------------------------------------------------------- бой: ввод

    private void handleBattleInput() {
        if (battle == null) {
            showCampaignState();
            return;
        }
        if (battle.over()) {
            checkBattleEnd();
            return;
        }
        if (dialog == Dialog.RETREAT) {
            if (key(Input.Keys.ENTER)) {
                battle.retreat();
                dialog = Dialog.NONE;
                checkBattleEnd();
            } else if (key(Input.Keys.ESCAPE)) {
                dialog = Dialog.NONE;
            }
            return;
        }
        if (battleMode == 3) {
            handleSpellMenuInput();
            return;
        }
        if (battleMode != 0) {
            handleCursorInput();
            return;
        }
        if (key(Input.Keys.ESCAPE) || key(Input.Keys.R)) {
            dialog = Dialog.RETREAT;
            return;
        }
        if (battle.state() != Battle.State.HERO_TURN) {
            return;
        }
        BattleStack cur = battle.current();
        if (key(Input.Keys.UP)) {
            if (cur != null) {
                battle.move(0, -1);
                checkBattleEnd();
            }
        } else if (key(Input.Keys.DOWN)) {
            if (cur != null) {
                battle.move(0, 1);
                checkBattleEnd();
            }
        } else if (key(Input.Keys.LEFT)) {
            if (cur != null) {
                battle.move(-1, 0);
                checkBattleEnd();
            }
        } else if (key(Input.Keys.RIGHT)) {
            if (cur != null) {
                battle.move(1, 0);
                checkBattleEnd();
            }
        } else if (key(Input.Keys.S)) {
            if (cur != null && cur.shots > 0) {
                battleMode = 1;
                placeCursorOnEnemy();
                statusMessage = "Выстрел: стрелки — цель, Enter — огонь, Esc — отмена";
            } else {
                statusMessage = "У этого стека нет выстрелов";
            }
        } else if (key(Input.Keys.F)) {
            if (cur != null && cur.type.flying()) {
                battleMode = 2;
                cursorX = cur.x;
                cursorY = cur.y;
                statusMessage = "Полёт: стрелки — клетка, Enter — лететь, Esc — отмена";
            } else {
                statusMessage = "Этот стек не летает";
            }
        } else if (key(Input.Keys.U)) {
            if (battle.spellAvailable()) {
                openSpellMenu();
            } else {
                statusMessage = battle.spellAvailable() ? "Нет боевых заклинаний" : "Магия в этом ходу недоступна";
            }
        } else if (key(Input.Keys.E) || key(Input.Keys.SPACE)) {
            if (cur != null) {
                battle.pass();
                checkBattleEnd();
            }
        } else if (key(Input.Keys.B)) {
            if (battle.deployReserve()) {
                statusMessage = "Резерв введён в бой";
            } else {
                statusMessage = "Резерв недоступен";
            }
        } else if (key(Input.Keys.TAB)) {
            cycleHeroStack();
        }
    }

    private void cycleHeroStack() {
        List<BattleStack> heroes = battle.heroes();
        if (heroes.isEmpty()) {
            return;
        }
        int curIdx = heroes.indexOf(battle.current());
        for (int k = 1; k <= heroes.size(); k++) {
            BattleStack s = heroes.get((curIdx + k + heroes.size()) % heroes.size());
            if (battle.select(s)) {
                statusMessage = "Выбран стек: " + s.type.name();
                return;
            }
        }
        statusMessage = "Других стеков для хода нет";
    }

    private void openSpellMenu() {
        spellList.clear();
        for (Spell sp : Spell.values()) {
            if (sp.isBattle() && campaign.hero().spells.count(sp) > 0) {
                spellList.add(sp);
            }
        }
        if (spellList.isEmpty()) {
            statusMessage = "Нет боевых заклинаний";
            return;
        }
        battleMode = 3;
        spellIndex = 0;
        statusMessage = "Магия: стрелки — выбор, Enter — применить, Esc — отмена";
    }

    private void handleSpellMenuInput() {
        if (key(Input.Keys.ESCAPE) || spellList.isEmpty()) {
            battleMode = 0;
            return;
        }
        if (key(Input.Keys.UP)) {
            spellIndex = (spellIndex + spellList.size() - 1) % spellList.size();
        } else if (key(Input.Keys.DOWN)) {
            spellIndex = (spellIndex + 1) % spellList.size();
        } else if (key(Input.Keys.ENTER)) {
            pendingSpell = spellList.get(spellIndex);
            spellTarget = null;
            battleMode = 4;
            if (pendingSpell.onOwnStack()) {
                placeCursorOnOwn();
            } else {
                placeCursorOnEnemy();
            }
            statusMessage = pendingSpell.title + ": выберите цель";
        }
    }

    private void handleCursorInput() {
        if (key(Input.Keys.ESCAPE)) {
            battleMode = 0;
            pendingSpell = null;
            spellTarget = null;
            statusMessage = "";
            return;
        }
        if (key(Input.Keys.UP)) {
            cursorY = Math.max(0, cursorY - 1);
        } else if (key(Input.Keys.DOWN)) {
            cursorY = Math.min(Battle.ROWS - 1, cursorY + 1);
        } else if (key(Input.Keys.LEFT)) {
            cursorX = Math.max(0, cursorX - 1);
        } else if (key(Input.Keys.RIGHT)) {
            cursorX = Math.min(Battle.COLS - 1, cursorX + 1);
        }
        if (!key(Input.Keys.ENTER)) {
            return;
        }
        switch (battleMode) {
            case 1 -> {
                BattleStack t = battle.at(cursorX, cursorY);
                if (t != null && t.enemy && battle.shoot(t)) {
                    battleMode = 0;
                    statusMessage = "";
                    checkBattleEnd();
                } else {
                    statusMessage = "Цельтесь во врага";
                }
            }
            case 2 -> {
                if (battle.fly(cursorX, cursorY)) {
                    battleMode = 0;
                    statusMessage = "";
                    checkBattleEnd();
                } else {
                    statusMessage = "Клетка занята или недоступна";
                }
            }
            case 4 -> castAtCursor();
            case 5 -> {
                if (battle.cast(pendingSpell, spellTarget, cursorX, cursorY)) {
                    battleMode = 0;
                    pendingSpell = null;
                    spellTarget = null;
                    statusMessage = "";
                    checkBattleEnd();
                } else {
                    statusMessage = "Нужна свободная клетка";
                }
            }
            default -> battleMode = 0;
        }
    }

    private void castAtCursor() {
        BattleStack t = battle.at(cursorX, cursorY);
        if (t == null || !t.alive()) {
            statusMessage = "Нужна цель";
            return;
        }
        if (pendingSpell.onOwnStack() && t.enemy) {
            statusMessage = "Нужен свой отряд";
            return;
        }
        if (!pendingSpell.onOwnStack() && !t.enemy) {
            statusMessage = "Нужен отряд врага";
            return;
        }
        if (pendingSpell == Spell.TELEPORT) {
            spellTarget = t;
            battleMode = 5;
            placeCursorOnFree();
            statusMessage = "ТЕЛЕПОРТ: выберите свободную клетку";
            return;
        }
        if (battle.cast(pendingSpell, t, cursorX, cursorY)) {
            battleMode = 0;
            pendingSpell = null;
            statusMessage = "";
            checkBattleEnd();
        } else {
            statusMessage = "Заклинание не сработало";
        }
    }

    private void placeCursorOnEnemy() {
        for (BattleStack s : battle.enemies()) {
            if (s.alive()) {
                cursorX = s.x;
                cursorY = s.y;
                return;
            }
        }
        cursorX = Battle.COLS - 1;
        cursorY = 0;
    }

    private void placeCursorOnOwn() {
        BattleStack cur = battle.current();
        if (cur != null && cur.alive()) {
            cursorX = cur.x;
            cursorY = cur.y;
            return;
        }
        for (BattleStack s : battle.heroes()) {
            if (s.alive()) {
                cursorX = s.x;
                cursorY = s.y;
                return;
            }
        }
        cursorX = 0;
        cursorY = 0;
    }

    private void placeCursorOnFree() {
        for (int y = 0; y < Battle.ROWS; y++) {
            for (int x = 0; x < Battle.COLS; x++) {
                if (battle.free(x, y)) {
                    cursorX = x;
                    cursorY = y;
                    return;
                }
            }
        }
    }

    // ---------------------------------------------------------------- отрисовка: старт

    private void drawStart() {
        byte[] bg = assets.screen("TITL");
        if (bg != null) {
            canvas.blitIndexed(bg, Canvas.W, Canvas.H, 0, 0, Canvas.W, Canvas.H, false);
        } else {
            canvas.clear(0x000044);
        }
        canvas.fillRect(24, 20, 592, 310, Canvas.BLACK);
        canvas.rect(24, 20, 592, 310, Canvas.GRAY);
        canvas.textCenterScaled("KING'S BOUNTY 2: МАЛЬГРИМИЯ", 32, Canvas.YELLOW, 2);
        canvas.textCenter("Продолжение оригинальной игры (1993)", 56, Canvas.WHITE);
        int y = 78;
        canvas.text("Сейвы:", 38, y, Canvas.GRAY);
        y += 14;
        if (saves.isEmpty()) {
            canvas.text("Файлы *.KB2 и KB2.DAT не найдены в " + saveDir, 38, y, Canvas.RED);
            y += 14;
        }
        for (int i = 0; i < saves.size() && i < 6; i++) {
            SaveEntry e = saves.get(i);
            String line;
            if (e.game == null) {
                line = e.name + "  — ошибка импорта";
            } else {
                ImportedGame g = e.game;
                line = String.format("%s  авт %d  зол %d  карт %d/5  сл. %d  %s",
                        e.name, g.hero().authority, g.hero().gold, g.ancientMap().parts(), g.difficulty(),
                        e.missing.isEmpty() ? "[ПОХОД]" : "[ПРОБНЫЙ]");
            }
            if (i == saveIndex) {
                canvas.fillRect(34, y - 2, 572, 12, Canvas.DARK_BLUE);
                canvas.text(line, 38, y, Canvas.YELLOW);
            } else {
                canvas.text(line, 38, y, e.game == null ? Canvas.RED : Canvas.WHITE);
            }
            y += 13;
        }
        if (!saves.isEmpty()) {
            SaveEntry sel = saves.get(saveIndex);
            y += 4;
            if (sel.game != null) {
                canvas.text("Части карты: " + sel.game.ancientMap().parts() + " из 5   Сложность: "
                        + sel.game.difficulty(), 38, y, Canvas.CYAN);
                y += 12;
                canvas.text("Армия: " + armySummary(sel.game), 38, y, Canvas.WHITE);
                y += 12;
                if (!sel.missing.isEmpty()) {
                    y = canvas.paragraph("Условие похода не выполнено: " + String.join("; ", sel.missing),
                            38, y, 68, 11, Canvas.RED, 2);
                    canvas.text("Будет запущен ПРОБНЫЙ ПОХОД (пометка на карте и в финале).", 38, y, Canvas.YELLOW);
                    y += 12;
                } else {
                    canvas.text("Условие похода выполнено — начнётся основной поход.", 38, y, Canvas.GREEN);
                    y += 12;
                }
            } else {
                canvas.paragraph("Не удалось прочитать файл: " + sel.error, 38, y, 68, 11, Canvas.RED, 2);
            }
        }
        if (Files.isRegularFile(autosavePath)) {
            canvas.text("R — продолжить автосохранение похода", 38, 280, Canvas.GREEN);
        }
        if (!statusMessage.isEmpty()) {
            canvas.text(statusMessage, 38, 292, Canvas.YELLOW);
        }
        canvas.text("Стрелки — выбор сейва   Enter — начать   Esc — выход", 38, 312, Canvas.GRAY);
    }

    private String armySummary(ImportedGame g) {
        StringBuilder sb = new StringBuilder();
        int n = 0;
        for (Army.Stack s : g.hero().army.stacks()) {
            if (n >= 3) {
                sb.append("...");
                break;
            }
            if (n > 0) {
                sb.append(", ");
            }
            sb.append(troopNameIn(g, s.type())).append(" x").append(s.count());
            n++;
        }
        return sb.length() == 0 ? "пусто" : sb.toString();
    }

    private String troopNameIn(ImportedGame g, int id) {
        for (TroopType t : originalTroops) {
            if (t.id() == id) {
                return t.name();
            }
        }
        for (TroopType t : g.murlants()) {
            if (t.id() == id) {
                return t.name();
            }
        }
        return String.valueOf(id);
    }

    private String troopName(int id) {
        try {
            return campaign != null ? campaign.catalog().get(id).name() : String.valueOf(id);
        } catch (RuntimeException e) {
            return String.valueOf(id);
        }
    }

    // ---------------------------------------------------------------- отрисовка: карта

    private void drawMap() {
        canvas.clear(0x000000);
        if (dialog == Dialog.HERO_STATUS) {
            HeroStatus.draw(canvas, assets, campaign);
            return;
        }
        if (dialog == Dialog.REORDER) {
            drawReorderDialog();
            return;
        }
        MapViewport view = MapViewport.at(campaign.x(), campaign.y());
        int camX = view.x();
        int camY = view.y();
        for (int row = 0; row < MapViewport.SIZE; row++) {
            for (int col = 0; col < MapViewport.SIZE; col++) {
                int wx = camX + col;
                int wy = camY + row;
                drawTile(campaign.tileAt(wx, wy), col * 96, row * 60);
            }
        }
        // объекты-ловушки (видны при магической силе >= 20)
        if (campaign.trapsVisible()) {
            for (Content.MapObject o : campaign.objects()) {
                if (!"trap".equals(o.type()) || campaign.isDone(o)) {
                    continue;
                }
                int sx = o.x() - camX;
                int sy = o.y() - camY;
                if (sx < 0 || sy < 0 || sx >= MapViewport.SIZE || sy >= MapViewport.SIZE) {
                    continue;
                }
                int px = sx * 96 + 38;
                int py = sy * 60 + 22;
                canvas.fillRect(px, py, 20, 18, Canvas.BLACK);
                canvas.rect(px, py, 20, 18, Canvas.RED);
                String mark = switch (o.kind() == null ? o.id() : o.kind()) {
                    case "whirlpool" -> "В";
                    case "ambush" -> "!";
                    default -> "^";
                };
                canvas.text(mark, px + 6, py + 5, Canvas.YELLOW);
            }
        }
        // герой
        int hx = campaign.x() - camX;
        int hy = campaign.y() - camY;
        if (hx >= 0 && hy >= 0 && hx < MapViewport.SIZE && hy < MapViewport.SIZE) {
            int heroSprite = campaign.isAboardShip() ? 0x0F : 0x06;
            canvas.blitSprite(assets.tileSprite(heroSprite), hx * 96, hy * 60, 96, 60, true);
        }
        drawMapPanel(camX, camY);
        drawMapBottom();
        if (weekReport != null) {
            drawWeekReport(weekReport);
            return;
        }
        switch (dialog) {
            case CONTINENT_MAP -> ContinentMap.draw(canvas, campaign, showFullMap);
            case TOWN -> drawTownDialog();
            case DWELLING -> drawDwellingDialog();
            case CONFIRM_FORTRESS -> drawFortressConfirm();
            case CONFIRM_AMBUSH -> drawAmbushConfirm();
            default -> {
            }
        }
    }

    private void drawTile(int code, int x, int y) {
        if (code == WorldMap.SHIP) {
            // Стоящий корабль накладывается на исходную воду или мост.
            drawTerrain(campaign.state().shipUnder, x, y);
            Assets.Sprite ship = assets.tileSprite(code);
            if (ship != null) {
                canvas.blitSprite(ship, x, y, 96, 60, true);
            }
        } else {
            drawTerrain(code, x, y);
        }
    }

    private void drawTerrain(int code, int x, int y) {
        if (code == WorldMap.BLACK_ROCK || code == WorldMap.LOCKED_GATE || code == WorldMap.DEEP_WATER) {
            canvas.fillRect(x, y, 96, 60, 0x222222);
            Assets.Sprite sp = assets.tileSprite(code);
            if (sp != null) {
                canvas.blitSprite(sp, x, y, 96, 60, true);
            }
            return;
        }
        int bank = code >> 4;
        int idx = code & 0x0F;
        if (bank == 0) {
            Assets.Sprite grass = assets.tileSprite(0x00);
            if (grass != null) {
                canvas.blitSprite(grass, x, y, 96, 60, false);
            } else {
                canvas.fillRect(x, y, 96, 60, 0x55FF55);
            }
            if (idx != 0) {
                Assets.Sprite obj = assets.tileSprite(code);
                if (obj != null) {
                    canvas.blitSprite(obj, x, y, 96, 60, true);
                }
            }
            return;
        }
        if (bank >= 2 && bank <= 5) {
            int base = switch (bank) {
                case 2 -> 0xAA5500;
                case 3 -> 0x0000AA;
                case 4 -> 0x00AA00;
                default -> 0x555555;
            };
            canvas.fillRect(x, y, 96, 60, base);
            Assets.Sprite sp = assets.tileSprite(code);
            if (sp != null) {
                canvas.blitSprite(sp, x, y, 96, 60, true);
            }
            return;
        }
        Assets.Sprite sp = assets.tileSprite(code);
        if (sp != null) {
            canvas.blitSprite(sp, x, y, 96, 60, false);
        } else {
            canvas.fillRect(x, y, 96, 60, 0x333333);
        }
    }

    private void drawMapPanel(int camX, int camY) {
        canvas.fillRect(480, 0, 160, 350, Canvas.BLACK);
        canvas.rect(480, 0, 160, 350, Canvas.GRAY);
        Hero h = campaign.hero();
        int x = 486;
        int y = 6;
        canvas.text(campaign.state().trial ? "ПРОБНЫЙ ПОХОД" : "МАЛЬГРИМИЯ", x, y, Canvas.YELLOW);
        y += 12;
        canvas.text("Золото " + h.gold, x, y, Canvas.WHITE);
        y += 10;
        canvas.text("Авторитет " + h.command(), x, y, Canvas.WHITE);
        y += 10;
        canvas.text("Недель " + campaign.weeksLeft(), x, y, Canvas.WHITE);
        y += 10;
        canvas.text("Время " + campaign.dayPoints() + "/200", x, y, Canvas.WHITE);
        y += 10;
        canvas.text("Маг.сила " + h.magicPower + " Мана " + h.mana, x, y, Canvas.CYAN);
        y += 10;
        canvas.text("Масштаб " + campaign.scale(), x, y, Canvas.GRAY);
        y += 14;
        canvas.text("Печати:", x, y, Canvas.GRAY);
        y += 10;
        for (String seal : new String[]{"bone", "forest", "stone"}) {
            boolean has = campaign.state().seals.contains(seal);
            String title = switch (seal) {
                case "bone" -> "Кость";
                case "forest" -> "Лес";
                default -> "Камень";
            };
            canvas.text((has ? "[x] " : "[ ] ") + title, x, y, has ? Canvas.GREEN : Canvas.GRAY);
            y += 10;
        }
        y += 4;
        canvas.text("Работники:", x, y, Canvas.GRAY);
        y += 10;
        canvas.text("Плотники " + h.workers.carpenters, x, y, Canvas.WHITE);
        y += 10;
        canvas.text("Лесорубы " + h.workers.lumberjacks, x, y, Canvas.WHITE);
        y += 10;
        canvas.text("Камнетёсы " + h.workers.stonecutters, x, y, Canvas.WHITE);
        y += 10;
        canvas.text("Землекопы " + h.workers.diggers, x, y, Canvas.WHITE);
        y += 14;
        if (dialog == Dialog.CONTINENT_MAP) {
            canvas.text("Карта земли", x, y, Canvas.YELLOW);
            canvas.text(showFullMap ? "Весь континент" : "Разведанные земли", x, y + 12, Canvas.WHITE);
            return;
        }
        if (campaign.isAboardShip()) {
            canvas.text("На корабле", x, y, Canvas.CYAN);
            y += 10;
            canvas.text("Стрелки - плыть", x, y, Canvas.GRAY);
            y += 10;
            canvas.text("К берегу - выйти", x, y, Canvas.GRAY);
        } else {
            canvas.text("Стрелки - идти", x, y, Canvas.GRAY);
            y += 10;
            canvas.text("C/L/S/D + стрелка", x, y, Canvas.GRAY);
            y += 10;
            canvas.text(" - работник", x, y, Canvas.GRAY);
        }
        y += 10;
        canvas.text("M - карта земли", x, y, Canvas.WHITE);
        y += 10;
        canvas.text("V - статус героя", x, y, Canvas.WHITE);
        y += 10;
        canvas.text("F5 - сохранить", x, y, Canvas.GRAY);
        y += 10;
        canvas.text("Esc - к сейвам", x, y, Canvas.GRAY);
        y += 12;
        canvas.text("X " + campaign.x() + " Y " + campaign.y(), x, y, Canvas.DARK_GRAY);
    }

    private void drawMapBottom() {
        canvas.fillRect(0, 300, 480, 50, Canvas.BLACK);
        canvas.rect(0, 300, 480, 50, Canvas.GRAY);
        if (dialog == Dialog.CONTINENT_MAP) {
            canvas.fillRect(7, 308, 6, 6, Canvas.RED);
            canvas.text("Ваше положение", 20, 307, Canvas.WHITE);
            if (campaign.ownsContinentMap()) {
                canvas.text(showFullMap ? "Пробел - только разведанные земли" : "Пробел - весь континент",
                        7, 324, Canvas.CYAN);
            } else if (campaign.landOwnerPresent()) {
                canvas.text("Карту продаёт Хозяин Земли в Причальном остроге.", 7, 324, Canvas.CYAN);
                canvas.text("Купите её до штурма крепости.", 7, 336, Canvas.GRAY);
            } else {
                canvas.text("Причальный острог взят. Доступна только разведка.", 7, 324, Canvas.GRAY);
            }
            return;
        }
        String line = statusMessage;
        if (line == null || line.isEmpty()) {
            Content.MapObject o = campaign.objectAt(campaign.x(), campaign.y());
            if (o != null && o.title() != null) {
                line = o.title();
            } else {
                int code = campaign.tileAt(campaign.x(), campaign.y());
                line = "Тайл 0x" + Integer.toHexString(code).toUpperCase();
            }
        }
        int y = 306;
        if (pendingWorker != null) {
            canvas.text(workerName(pendingWorker) + ": выберите направление", 6, y, Canvas.YELLOW);
            y += 12;
        }
        canvas.paragraph(line, 6, y, 57, 11, Canvas.WHITE, 3);
    }

    private void panel(int x, int y, int w, int h) {
        canvas.fillRect(x, y, w, h, Canvas.BLACK);
        canvas.rect(x, y, w, h, Canvas.YELLOW);
    }

    /** Все десять возможных потерь помещаются на одном экране. */
    private void drawWeekReport(Campaign.WeekReport report) {
        int height = 146 + report.losses().size() * 15;
        int top = (Canvas.H - height) / 2;
        panel(52, top, 536, height);
        canvas.textCenter("НОВАЯ НЕДЕЛЯ   /   Осталось недель " + report.weeksLeft(), top + 13, Canvas.YELLOW);
        String[] labels = {"Доход", "За роспуск отрядов", "Содержание армии", "В казне"};
        long[] amounts = {report.income(), report.compensation(), report.paid(), report.balance()};
        for (int i = 0; i < labels.length; i++) {
            int y = top + 34 + i * 15;
            int color = i == 3 ? Canvas.CYAN : Canvas.WHITE;
            canvas.text(labels[i], 78, y, color);
            String value = "$" + amounts[i];
            canvas.text(value, 562 - value.length() * 8, y, color);
        }
        canvas.fillRect(78, top + 94, 484, 1, Canvas.GRAY);
        int y = top + 104;
        if (report.losses().isEmpty()) {
            canvas.textCenter("Все отряды остались в строю", y, Canvas.GREEN);
        }
        for (WeeklyUpkeep.Loss loss : report.losses()) {
            String name = campaign.catalog().get(loss.stack().type()).name();
            String reason = loss.reason() == WeeklyUpkeep.Reason.EXPIRED
                    ? "Истёк срок" : "Роспуск  +$" + loss.compensation();
            canvas.text((loss.slot() + 1) + ". " + truncate(name, 19) + " x" + loss.stack().count(),
                    78, y, Canvas.WHITE);
            canvas.text(reason, 562 - reason.length() * 8, y, Canvas.RED);
            y += 15;
        }
        canvas.textCenter("Enter - продолжить", top + height - 19, Canvas.GREEN);
    }

    private void drawTownDialog() {
        Content.MapObject town = campaign.object("town", dialogId);
        String title = town != null && town.title() != null ? town.title() : "Город";
        switch (townScreen) {
            case CONTRACT -> drawTownContract(title);
            case CASTLE -> drawTownCastle(title);
            case WORKERS -> drawTownWorkers(title);
            case MARKET -> drawTownMarket(title);
            case QUANTITY -> {
                if (quantityReturn == TownScreen.WORKERS) {
                    drawTownWorkers(title);
                } else {
                    drawTownMarket(title);
                }
                drawTownQuantity();
            }
            default -> drawTownMenu(title);
        }
    }

    private void drawTownMenu(String title) {
        panel(80, 70, 480, 215);
        canvas.text("Город " + title, 92, 80, Canvas.YELLOW);
        canvas.text("Деньги: $" + campaign.hero().gold, 330, 80, Canvas.WHITE);
        int y = 96;
        for (String line : campaign.townMenu(dialogId)) {
            canvas.text(line, 100, y, Canvas.WHITE);
            y += 12;
        }
        y += 4;
        canvas.text("Клавиши \"1\"..\"7\" активны  Esc-выход", 92, y, Canvas.GRAY);
        y += 14;
        drawStatus(y);
    }

    private void drawStatus(int y) {
        if (!statusMessage.isEmpty()) {
            canvas.paragraph(statusMessage, 92, y, 56, 11, Canvas.CYAN, 3);
        }
    }

    private void drawTownContract(String title) {
        panel(90, 100, 460, 130);
        canvas.text("Контракт", 102, 110, Canvas.YELLOW);
        if (townOffer == null) {
            return;
        }
        canvas.text("Нужно взять замок: " + townOffer.title(), 102, 126, Canvas.WHITE);
        canvas.text("Он оценен по контракту в: $" + townOffer.estimate(), 102, 140, Canvas.WHITE);
        canvas.text("Вы согласны заключить контракт? (Y-да/N-нет)", 102, 158, Canvas.CYAN);
        canvas.text("Y - заключить   N/Esc - нет", 102, 186, Canvas.GREEN);
        drawStatus(204);
    }

    private void drawTownCastle(String title) {
        panel(90, 85, 460, 165);
        canvas.text("Замок " + (townCastle != null ? townCastle.title() : ""), 102, 95, Canvas.YELLOW);
        int y = 112;
        if (townCastle != null) {
            for (Campaign.StackInfo s : townCastle.stacks()) {
                canvas.text(s.troop() + " : " + s.qualitative(), 110, y, Canvas.WHITE);
                y += 12;
            }
        }
        canvas.text("Esc - назад", 102, y + 10, Canvas.GRAY);
    }

    private void drawTownWorkers(String title) {
        panel(90, 75, 460, 170);
        canvas.text("РАБОТНИКИ", 102, 85, Canvas.YELLOW);
        canvas.text("Золото: $" + campaign.hero().gold, 102, 99, Canvas.WHITE);
        int[] stock = campaign.townWorkers(dialogId);
        int y = 114;
        for (int i = 0; i < Campaign.TOWN_WORKER_TYPES; i++) {
            String line = (i + 1) + ") " + Campaign.TOWN_WORKER_NAMES[i] + " ($" + Campaign.TOWN_WORKER_PRICES[i]
                    + "): " + stock[i];
            canvas.text(line, 110, y, stock[i] > 0 ? Canvas.WHITE : Canvas.GRAY);
            y += 12;
        }
        canvas.text("1..4 - выбрать работников   Esc - назад", 102, y + 8, Canvas.GREEN);
        drawStatus(y + 24);
    }

    private void drawTownMarket(String title) {
        panel(50, 62, 540, 240);
        canvas.text("Таб-купля/продажа  \"1\"..\"7\"-выбор товара  Esc-выход", 62, 72, Canvas.YELLOW);
        String mode = marketSell ? "Продать(за#1)" : "Купить(за#1)";
        canvas.text(mode + "   Деньги: $" + campaign.hero().gold + "   " + (marketSell ? "ПРОДАЖА" : "КУПЛЯ"),
                62, 86, Canvas.CYAN);
        List<Campaign.MarketRow> rows = campaign.market(dialogId);
        int y = 104;
        for (int g = 0; g < rows.size(); g++) {
            Campaign.MarketRow r = rows.get(g);
            int first = marketSell ? campaign.state().convoy[g] : r.stock();
            String line = String.format("%d) %-8s %4d %4d %4d", g + 1, r.name(), first, r.buy(), r.sell());
            canvas.text(line, 62, y, first > 0 ? Canvas.WHITE : Canvas.GRAY);
            y += 12;
        }
        canvas.text("Tab - купля/продажа   1..7 - количество   Esc - назад", 62, y + 6, Canvas.GREEN);
        drawStatus(y + 22);
    }

    private void drawTownQuantity() {
        panel(170, 130, 300, 86);
        canvas.text("Сколько?", 182, 140, Canvas.YELLOW);
        String what = switch (quantityKind) {
            case WORKER -> Campaign.TOWN_WORKER_NAMES[quantityIndex];
            case BUY_GOOD -> "Купить: " + Campaign.GOODS_NAMES[quantityIndex];
            case SELL_GOOD -> "Продать: " + Campaign.GOODS_NAMES[quantityIndex];
        };
        canvas.text(what, 182, 156, Canvas.WHITE);
        canvas.text((quantityInput.isEmpty() ? "_" : quantityInput), 182, 170, Canvas.CYAN);
        canvas.text("Enter - ок   Esc - отмена", 182, 192, Canvas.GRAY);
    }

    private void drawDwellingDialog() {
        Content.MapObject d = campaign.object("dwelling", dialogId);
        panel(100, 80, 440, 190);
        if (d == null) {
            return;
        }
        TroopType t = campaign.catalog().get(d.troop());
        Hero h = campaign.hero();
        canvas.text("Жилище: " + t.name(), 112, 90, Canvas.YELLOW);
        canvas.text("Цена " + t.cost() + "  HP " + t.hp() + "  Удар " + t.attack(), 112, 104, Canvas.WHITE);
        canvas.text("Шаги " + t.moves() + "  Ответы " + t.retaliations() + "  Выстрелы " + t.shots()
                + (t.flying() ? "  Летает" : ""), 112, 116, Canvas.WHITE);
        canvas.text("Запас в жилище: " + campaign.dwellingStock(dialogId), 112, 130, Canvas.CYAN);
        canvas.text("Золото: " + h.gold + "   Предел: " + (h.command() / t.hp()) + "   В армии: "
                + h.army.countOf(t.id()), 112, 142, Canvas.WHITE);
        canvas.text("Enter - нанять 1", 112, 164, Canvas.GREEN);
        canvas.text("M - нанять максимум", 112, 176, Canvas.GREEN);
        canvas.text("Esc - выйти", 112, 188, Canvas.GRAY);
        if (!statusMessage.isEmpty()) {
            canvas.paragraph(statusMessage, 112, 206, 52, 11, Canvas.YELLOW, 4);
        }
    }

    private void drawFortressConfirm() {
        if (campaign.canVisitLandOwner()) {
            drawLandOwner();
            return;
        }
        Content.MapObject f = campaign.object("fortress", dialogId);
        panel(120, 110, 400, 130);
        canvas.text("Штурм крепости", 132, 120, Canvas.YELLOW);
        canvas.text(f != null ? Garrisons.title(campaign.content(), f.id()) : dialogId, 132, 136, Canvas.WHITE);
        if (f != null && f.onCapture() != null) {
            StringBuilder sb = new StringBuilder("Награда: ");
            for (Content.Effect e : f.onCapture()) {
                if (e.grantSeal() != null) {
                    sb.append("Печать (").append(e.grantSeal()).append(") ");
                }
                if (e.openGate() != null) {
                    sb.append("открывает путь ").append(e.openGate()).append(" ");
                }
            }
            canvas.text(sb.toString(), 132, 150, Canvas.CYAN);
        }
        canvas.text("Перед боем делается автосохранение.", 132, 166, Canvas.GRAY);
        canvas.text("Enter - в бой", 132, 188, Canvas.GREEN);
        canvas.text("Esc - отступить", 132, 200, Canvas.GRAY);
    }

    private void drawLandOwner() {
        panel(88, 78, 464, 168);
        canvas.textCenter("ХОЗЯИН ЗЕМЛИ", 91, Canvas.YELLOW);
        canvas.textCenter(Garrisons.title(content, dialogId), 107, Canvas.WHITE);
        canvas.text("Золото: $" + campaign.hero().gold, 104, 129, Canvas.CYAN);
        if (campaign.ownsContinentMap()) {
            canvas.text("Полная карта куплена.", 104, 148, Canvas.GREEN);
        } else {
            canvas.text("1 - купить карту Мальгримии за $" + Campaign.CONTINENT_MAP_PRICE, 104, 148, Canvas.GREEN);
            canvas.text("После захвата крепости купить карту нельзя.", 104, 162, Canvas.YELLOW);
        }
        if (campaign.hero().siegeEngine) {
            canvas.text("Enter - штурмовать крепость и открыть мосты", 104, 187, Canvas.WHITE);
            canvas.text("Перед боем делается автосохранение.", 104, 201, Canvas.GRAY);
        } else {
            canvas.text("Для штурма нужно стенобитное орудие.", 104, 187, Canvas.GRAY);
        }
        canvas.text("Esc - уйти", 104, 221, Canvas.GREEN);
    }

    private void drawAmbushConfirm() {
        panel(130, 110, 380, 120);
        canvas.text("Засада в лабиринте!", 142, 122, Canvas.RED);
        canvas.text("Из тени выходит вражеская армия.", 142, 138, Canvas.WHITE);
        canvas.text("Enter - принять бой", 142, 168, Canvas.GREEN);
        canvas.text("Esc - отойти", 142, 180, Canvas.GRAY);
    }

    private void drawReorderDialog() {
        panel(70, 45, 500, 260);
        String stage = campaign.nextCastleStage();
        String title = content.balance().garrisons().get(stage).title();
        canvas.textCenter("ТЁМНЫЙ ЗАМОК   /   " + stage + "   " + title, 55, Canvas.YELLOW);
        canvas.text("Перестановка отрядов    Фронт 1-5    Резерв 6-10", 82, 69, Canvas.CYAN);
        int y = 86;
        for (int i = 0; i < Army.SIZE; i++) {
            Army.Stack s = campaign.hero().army.get(i);
            String line = (i + 1) + ". " + (s == null ? "(пусто)" : troopName(s.type()) + " x" + s.count());
            if (i == reorderSel) {
                canvas.fillRect(78, y - 2, 484, 12, Canvas.DARK_BLUE);
            }
            int col = i == reorderSel ? Canvas.YELLOW : (i == reorderMark ? Canvas.CYAN : Canvas.WHITE);
            canvas.text(line, 86, y, col);
            if (i == reorderMark) {
                canvas.text("<", 540, y, Canvas.CYAN);
            }
            y += 13;
        }
        canvas.text("Стрелки - выбрать   Space - пометить/поменять", 82, 228, Canvas.GREEN);
        canvas.text("Enter или C - в бой   Esc - снять отметку", 82, 242, Canvas.GREEN);
        canvas.text("Пополнить армию между боями нельзя.", 82, 262, Canvas.GRAY);
        if (!statusMessage.isEmpty()) {
            canvas.text(truncate(statusMessage, 59), 82, 280, Canvas.CYAN);
        }
    }

    // ---------------------------------------------------------------- отрисовка: бой

    private void drawBattle() {
        canvas.clear(0x000022);
        for (int y = 0; y < Battle.ROWS; y++) {
            for (int x = 0; x < Battle.COLS; x++) {
                int cx = x * 80;
                int cy = 40 + y * 56;
                canvas.fillRect(cx, cy, 80, 56, (x + y) % 2 == 0 ? 0x000044 : 0x000066);
                canvas.rect(cx, cy, 80, 56, 0x333333);
            }
        }
        BattleStack cur = battle.current();
        if (battle.state() == Battle.State.HERO_TURN && cur != null && cur.alive()) {
            canvas.rect(cur.x * 80, 40 + cur.y * 56, 80, 56, Canvas.YELLOW);
        }
        for (BattleStack s : battle.heroes()) {
            drawStack(s);
        }
        for (BattleStack s : battle.enemies()) {
            drawStack(s);
        }
        if (battleMode != 0 && battleMode != 3) {
            int cx = cursorX * 80;
            int cy = 40 + cursorY * 56;
            canvas.rect(cx + 2, cy + 2, 76, 52, Canvas.CYAN);
            canvas.rect(cx + 3, cy + 3, 74, 50, Canvas.CYAN);
        }
        drawBattlePanel();
        drawBattleBottom();
        if (battleMode == 3) {
            drawSpellMenu();
        }
        if (dialog == Dialog.RETREAT) {
            panel(140, 120, 360, 100);
            canvas.text("Сдаться и закончить поход?", 152, 132, Canvas.RED);
            canvas.text("Любое поражение на Мальгримии — конец игры.", 152, 146, Canvas.GRAY);
            canvas.text("Enter - да, Esc - нет", 152, 176, Canvas.GREEN);
        }
    }

    private void drawStack(BattleStack s) {
        if (!s.alive()) {
            return;
        }
        int cx = s.x * 80;
        int cy = 40 + s.y * 56;
        Assets.Sprite sp = assets.troopSprite(s.type.id());
        if (sp != null) {
            canvas.blitSprite(sp, cx + 2, cy + 1, 76, 52, true);
        } else {
            canvas.fillRect(cx + 6, cy + 6, 68, 44, s.enemy ? 0xAA0000 : 0x0000AA);
        }
        String cnt = String.valueOf(s.count);
        canvas.fillRect(cx + 2, cy + 43, cnt.length() * 8 + 3, 11, Canvas.BLACK);
        canvas.text(cnt, cx + 4, cy + 45, s.enemy ? Canvas.RED : Canvas.WHITE);
        if (s.outOfControl) {
            canvas.text("!", cx + 66, cy + 3, Canvas.RED);
        }
        if (s.bound) {
            canvas.text("П", cx + 2, cy + 3, Canvas.CYAN);
        }
    }

    private void drawBattlePanel() {
        canvas.fillRect(480, 0, 160, 350, Canvas.BLACK);
        canvas.rect(480, 0, 160, 350, Canvas.GRAY);
        int x = 486;
        int y = 6;
        canvas.text("БОЙ", x, y, Canvas.YELLOW);
        y += 11;
        String gid = campaign.pendingGarrison();
        Content.Garrison g = gid == null ? null : content.balance().garrisons().get(gid);
        canvas.text(truncate(g != null ? g.title() : (gid == null ? "" : gid), 19), x, y, Canvas.CYAN);
        y += 11;
        canvas.text("Ход: " + (battle.state() == Battle.State.HERO_TURN ? "герой" : "враг"), x, y, Canvas.WHITE);
        y += 11;
        BattleStack cur = battle.current();
        if (cur != null) {
            canvas.text("Стек: " + truncate(cur.type.name(), 18), x, y, Canvas.YELLOW);
            y += 10;
            canvas.text("Воинов: " + cur.count, x, y, Canvas.WHITE);
            y += 10;
            canvas.text("HP: " + cur.pool + " (" + cur.type.hp() + ")", x, y, Canvas.WHITE);
            y += 10;
            canvas.text("Выстр. " + cur.shots + " Ходы " + cur.movesLeft, x, y, Canvas.WHITE);
            y += 10;
            canvas.text("Ответы: " + cur.retaliations, x, y, Canvas.WHITE);
            y += 10;
            if (cur.outOfControl) {
                canvas.text("НЕ СЛУШАЕТСЯ!", x, y, Canvas.RED);
                y += 10;
            }
            if (cur.bound) {
                canvas.text("ОПУТАНЫ", x, y, Canvas.CYAN);
                y += 10;
            }
        } else {
            y += 30;
        }
        canvas.text("Резерв: " + battle.reserve().size(), x, y, Canvas.GRAY);
        y += 11;
        canvas.text("Врагов: " + battle.enemies().stream().filter(BattleStack::alive).count(), x, y, Canvas.GRAY);
        y += 12;
        canvas.text("Магия (U):", x, y, Canvas.CYAN);
        y += 10;
        int shown = 0;
        for (Spell sp : Spell.values()) {
            int c = campaign.hero().spells.count(sp);
            if (sp.isBattle() && c > 0 && shown < 5) {
                canvas.text(truncate(sp.title + " x" + c, 19), x, y, Canvas.WHITE);
                y += 10;
                shown++;
            }
        }
        if (shown == 0) {
            canvas.text("нет", x, y, Canvas.DARK_GRAY);
            y += 10;
        }
        y += 4;
        canvas.text("Стрелки - идти/удар", x, y, Canvas.GRAY);
        y += 10;
        canvas.text("S - выстрел  F - полёт", x, y, Canvas.GRAY);
        y += 10;
        canvas.text("E - пропуск  B - резерв", x, y, Canvas.GRAY);
        y += 10;
        canvas.text("Tab - другой стек", x, y, Canvas.GRAY);
        y += 10;
        canvas.text("R/Esc - сдаться", x, y, Canvas.GRAY);
    }

    private void drawBattleBottom() {
        canvas.fillRect(0, 320, 640, 30, Canvas.BLACK);
        canvas.rect(0, 320, 640, 30, Canvas.GRAY);
        String first = statusMessage;
        int col = Canvas.YELLOW;
        if (battleMode == 1) {
            first = "Выстрел: стрелки — цель, Enter — огонь, Esc — отмена";
            col = Canvas.CYAN;
        } else if (battleMode == 2) {
            first = "Полёт: стрелки — клетка, Enter — лететь, Esc — отмена";
            col = Canvas.CYAN;
        } else if (battleMode == 4 || battleMode == 5) {
            first = pendingSpell == null ? "" : pendingSpell.title + ": стрелки — цель, Enter — применить";
            col = Canvas.CYAN;
        }
        if (first == null || first.isEmpty()) {
            List<String> log = battle.log();
            if (!log.isEmpty()) {
                first = log.get(log.size() - 1);
                col = Canvas.GRAY;
            }
        }
        canvas.text(truncate(first == null ? "" : first, 78), 4, 323, col);
        List<String> log = battle.log();
        if (log.size() >= 2) {
            canvas.text(truncate(log.get(log.size() - 2), 78), 4, 337, Canvas.GRAY);
        }
    }

    private void drawSpellMenu() {
        panel(100, 70, 440, 220);
        canvas.text("Боевые заклинания", 112, 80, Canvas.YELLOW);
        canvas.text("Сила магии: " + campaign.hero().magicPower, 112, 94, Canvas.CYAN);
        int y = 112;
        for (int i = 0; i < spellList.size() && i < 10; i++) {
            Spell sp = spellList.get(i);
            String line = sp.title + "  x" + campaign.hero().spells.count(sp);
            if (i == spellIndex) {
                canvas.fillRect(106, y - 2, 428, 12, Canvas.DARK_BLUE);
                canvas.text(line, 112, y, Canvas.YELLOW);
            } else {
                canvas.text(line, 112, y, Canvas.WHITE);
            }
            y += 13;
        }
        canvas.text("Стрелки - выбор, Enter - применить, Esc - отмена", 112, 270, Canvas.GREEN);
    }

    private static String truncate(String s, int max) {
        if (s == null) {
            return "";
        }
        if (s.length() <= max) {
            return s;
        }
        return s.substring(0, Math.max(0, max - 2)) + "..";
    }

    // ---------------------------------------------------------------- отрисовка: финал

    private void drawEnd(boolean victory) {
        byte[] bg = assets.screen(victory ? "TITL" : "YOULOSE");
        if (bg != null) {
            canvas.blitIndexed(bg, Canvas.W, Canvas.H, 0, 0, Canvas.W, Canvas.H, false);
        } else {
            canvas.clear(victory ? 0x000044 : 0x440000);
        }
        canvas.fillRect(70, 60, 500, 230, Canvas.BLACK);
        canvas.rect(70, 60, 500, 230, victory ? Canvas.YELLOW : Canvas.RED);
        canvas.textCenterScaled(victory ? "ПОБЕДА!" : "ПОРАЖЕНИЕ", 78, victory ? Canvas.YELLOW : Canvas.RED, 2);
        int y = 116;
        if (victory) {
            canvas.textCenter("Ундин повержен, Мальгримия свободна!", y, Canvas.WHITE);
            y += 16;
            canvas.textCenter("Тёмный замок пал, три стражи прорваны.", y, Canvas.GRAY);
        } else {
            canvas.textCenter(campaign != null && campaign.over() && campaign.state().defeat
                    ? "Поход окончен. Мальгримия осталась во власти Ундина." : "Поражение", y, Canvas.WHITE);
            y += 16;
            canvas.textCenter("Любое поражение на Мальгримии — конец игры.", y, Canvas.GRAY);
        }
        if (campaign != null) {
            y += 24;
            Hero h = campaign.hero();
            canvas.textCenter("Золото: " + h.gold + "   Авторитет: " + h.command(), y, Canvas.CYAN);
            y += 14;
            canvas.textCenter("Осталось недель: " + campaign.weeksLeft()
                    + "   Печатей: " + campaign.state().seals.size() + "/3", y, Canvas.WHITE);
            if (campaign.state().trial) {
                y += 20;
                canvas.textCenter("ПРОБНЫЙ ПОХОД", y, Canvas.RED);
            }
        }
        canvas.textCenter("Enter — в начало", 266, Canvas.GREEN);
    }
}
