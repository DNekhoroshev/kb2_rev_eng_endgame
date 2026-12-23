package core.campaign.malgrimia;

import core.model.Hero;
import core.model.TroopType;

import java.util.ArrayList;
import java.util.BitSet;
import java.util.LinkedHashMap;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;

/** Всё изменяемое состояние похода; сериализуется в автосохранение как есть. */
public final class CampaignState {
    public Hero hero;
    public List<TroopType> originalTroops = new ArrayList<>();
    public List<TroopType> murlants = new ArrayList<>();
    public boolean trial;
    /** Число частей древней карты при высадке. В старых пробных походах неизвестно. */
    public int ancientMapParts = -1;
    /** Масштаб сил врага, фиксируется при высадке. */
    public long scale;
    public int x;
    public int y;
    public int weeksLeft;
    public int dayPoints = 200;
    public int troopOfWeek;
    /** Число выигранных боёв Тёмного замка. При 1 и 2 поход продолжается с перестановки. */
    public int castleStage;
    public boolean victory;
    public boolean defeat;
    public Set<String> seals = new LinkedHashSet<>();
    public Set<String> done = new LinkedHashSet<>();
    public Set<String> openGates = new LinkedHashSet<>();
    public Map<String, Integer> dwellingStock = new LinkedHashMap<>();
    /** Клетки карты 66×66 в порядке строк экрана: индекс {@code y * width + x}. */
    public byte[] tiles;
    /** Разведка Мальгримии в том же порядке, что и tiles. Покупка карты её не меняет. */
    public BitSet explored = new BitSet();
    public boolean ownsContinentMap;

    // ---------------------------------------------------------------- город (оригинал §3.5–3.6)

    /** Цель контракта (id крепости) или {@code null}. */
    public String contractId;
    /** Последний предложенный замок в очереди контрактов (индекс в списке крепостей, -1 — ещё не предлагали). */
    public int contractCursor = -1;
    /** В плавании координаты совпадают с героем, на стоянке shipUnder хранит тайл под кораблём. */
    public int shipX = -1;
    public int shipY = -1;
    public int shipUnder;
    /** Аналог DS:0D4E. В плавании на карте остаётся рельеф, корабль рисуется вместе с героем. */
    public boolean aboardShip;
    /** Заклинание каждого города (индекс {@link core.model.Spell}) — назначается при старте похода. */
    public Map<String, Integer> townSpells = new LinkedHashMap<>();
    /** Текущий запас работников города: плотники, лесорубы, землекопы, камнетесы (порядок экрана). */
    public Map<String, int[]> townWorkers = new LinkedHashMap<>();
    /** Рынок: город, для которого сгенерированы цены (аналог 0xD50), и три колонки по 7 товаров. */
    public String marketTown;
    public int[] marketStock;
    public int[] marketBuy;
    public int[] marketSell;
    /** Обоз героя (аналог 707C) и максимальная цена покупки (708A). */
    public int[] convoy = new int[Campaign.GOODS];
    public int[] maxBuy = new int[Campaign.GOODS];
    /** Шагов с последнего выхода с рынка (аналог 0xD4F); больше 40 — цены обновляются. */
    public int marketSteps;
    /** Переключатель недельного пополнения работников (аналог 0xC68): при 1 — пополнить случайный город. */
    public int weekParity = 1;
}
