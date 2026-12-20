package core.campaign.malgrimia;

import core.model.Hero;
import core.model.TroopType;

import java.util.ArrayList;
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
    /** Масштаб сил врага, фиксируется при высадке. */
    public long scale;
    public int x;
    public int y;
    public int weeksLeft;
    public int dayPoints = 200;
    public int troopOfWeek;
    public int castleStage;
    public boolean victory;
    public boolean defeat;
    public Set<String> seals = new LinkedHashSet<>();
    public Set<String> done = new LinkedHashSet<>();
    public Set<String> openGates = new LinkedHashSet<>();
    public Map<Integer, Integer> landingCounts = new LinkedHashMap<>();
    public Map<String, Integer> dwellingStock = new LinkedHashMap<>();
    /** Клетки карты 66×66 в порядке строк экрана: индекс {@code y * width + x}. */
    public byte[] tiles;
}
