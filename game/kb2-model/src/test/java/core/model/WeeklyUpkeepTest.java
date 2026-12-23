package core.model;

import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.Timeout;

import java.util.List;
import java.util.Set;

import static org.junit.jupiter.api.Assertions.*;

@Timeout(value = 3, threadMode = Timeout.ThreadMode.SEPARATE_THREAD)
class WeeklyUpkeepTest {
    private final Army army = new Army();
    private final TroopCatalog troops = new TroopCatalog(List.of());

    private void paid(int slot, int id, int price, int count) {
        troops.put(new TroopType(id, "Отряд", price, 1, false, 1, 0, 10, 1, 0, 0, Set.of()));
        army.set(slot, new Army.Stack(id, count));
    }

    private void murlant(int slot, int id, int weeks) {
        troops.put(new TroopType(id, "Мурланты", 10, 1, false, 1, 0, 10, 1, 4, weeks, Set.of(Ability.MURLANT)));
        army.set(slot, new Army.Stack(id, 100));
    }

    private WeeklyUpkeep.Result settle(long gold) {
        return WeeklyUpkeep.calculate(army, troops, gold);
    }

    @Test
    void расходыВСтатусеУчитываютРезервИСловоЦеныМурлантовБезСписания() {
        assertEquals(0, army.statusExpenses(troops));
        paid(0, 1, 13, 3);
        paid(9, 1, 13, 3);
        paid(5, 33, 40_000, 65_535);
        army.set(6, new Army.Stack(25, 100));
        troops.put(new TroopType(25, "Мурланты", 10, 1, false, 1, 0, 10, 1, 4, 4,
                Set.of(Ability.MURLANT), 2).withLifeWeeks(3));
        assertEquals(131_070_002 + 100 * (512 + 3) / 20, army.statusExpenses(troops));
        assertEquals(3, troops.get(25).lifeWeeks());
        assertEquals(131_070_002, settle(200_000_000).paid());
    }

    @Test
    void округлениеПоСлотамИБольшоеПроизведение() {
        paid(0, 1, 13, 3);
        paid(9, 1, 13, 3);
        assertEquals(2, settle(2).paid());
        paid(5, 33, 40_000, 65_535);
        assertEquals(131_070_002, settle(200_000_000).paid());
    }

    @Test
    void новыеВойскаПлатные() {
        murlant(0, 25, 4);
        paid(1, 30, 4500, 2);
        assertEquals(450, settle(450).paid());
        paid(2, 31, 8000, 1);
        paid(3, 32, 7500, 1);
        paid(4, 33, 14000, 1);
        assertEquals(1925, settle(2000).paid());
    }

    @Test
    void точноеРавенствоИПустаяАрмия() {
        assertEquals(0, settle(0).balance());
        assertThrows(IllegalStateException.class, () -> settle(-1));
        paid(0, 1, 1000, 1);
        var result = settle(50);
        assertEquals(0, result.balance());
        assertTrue(result.losses().isEmpty());
        assertEquals(army.get(0), result.army().get(0));
    }

    @Test
    void равенствоПослеКомпенсацииБезПовторногоСтарения() {
        paid(1, 1, 1000, 1);
        paid(8, 1, 1000, 1);
        murlant(9, 25, 2);
        var result = settle(40);
        assertEquals(List.of(new WeeklyUpkeep.Loss(1, army.get(1), WeeklyUpkeep.Reason.DISBANDED, 10)),
                result.losses());
        assertNull(result.army().get(1));
        assertEquals(army.get(8), result.army().get(8));
        assertEquals(0, result.balance());
        assertEquals(50, result.paid());
        assertEquals(1, result.lifeWeeks().get(25));
        assertNotNull(result.army().get(9));
    }

    @Test
    void повторныйДефицитИИстечениеСрока() {
        paid(0, 1, 1000, 1);
        paid(5, 1, 1000, 2);
        paid(9, 2, 400, 1);
        murlant(3, 25, 2);
        var result = settle(0);
        assertEquals(List.of(
                new WeeklyUpkeep.Loss(5, army.get(5), WeeklyUpkeep.Reason.DISBANDED, 20),
                new WeeklyUpkeep.Loss(3, army.get(3), WeeklyUpkeep.Reason.EXPIRED, 0),
                new WeeklyUpkeep.Loss(0, army.get(0), WeeklyUpkeep.Reason.DISBANDED, 10)), result.losses());
        assertEquals(army.get(9), result.army().get(9));
        assertEquals(30, result.compensation());
        assertEquals(20, result.paid());
        assertEquals(10, result.balance());
        assertEquals(4, army.stacks().size());
        assertEquals(2, troops.get(25).lifeWeeks());
    }

    @Test
    void последнийОтрядБезКомпенсации() {
        paid(9, 1, 99, 1);
        var result = settle(0);
        assertTrue(result.army().isEmpty());
        assertEquals(0, result.balance());
        assertEquals(0, result.compensation());
    }

    @Test
    void срокОбщийДляСлотовНоРаздельныйДляТипов() {
        murlant(0, 25, 2);
        army.set(6, army.get(0));
        murlant(1, 26, 0);
        murlant(2, 27, 1);
        murlant(3, 28, 5);
        army.set(3, null);
        var result = settle(0);
        assertEquals(1, result.lifeWeeks().get(25));
        assertEquals(255, result.lifeWeeks().get(26));
        assertFalse(result.lifeWeeks().containsKey(28));
        assertNotNull(result.army().get(0));
        assertNull(result.army().get(6));
        assertNull(result.army().get(2));
        assertEquals(0, result.compensation());
    }
}
