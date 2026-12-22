package combat;

import java.util.ArrayList;
import java.util.List;
import java.util.function.Predicate;

/**
 * Инвентарь: общее хранилище предметов свиты.
 * Владеет предметами и работает с ними только через ссылку на базовый класс.
 *
 * Коллекция — ArrayList&lt;BaseItem&gt;: в нём лежат объекты разных классов иерархии
 * (Weapon, Armor, Consumable), и все они проходят через ссылку на базовый класс.
 * ArrayList выбран потому, что предметы добавляются в конец и к ним обращаются по номеру —
 * обе операции быстрые. Ручных циклов по предметам нет: поиск, сортировку, печать и удаление
 * делают методы коллекций и Stream API.
 */
public class Inventory {
    // Правило предметной области: в инвентаре не больше MAX_CAPACITY предметов.
    public static final int MAX_CAPACITY = 8;

    private final String name;
    private final List<BaseItem> items = new ArrayList<>();

    public Inventory(String name) {
        this.name = name;
    }

    public String getName() {
        return name;
    }

    // Проверка правила: инвентарь заполнен, добавить предмет нельзя.
    public boolean isFull() {
        return items.size() >= MAX_CAPACITY;
    }

    // Принимает предмет во владение. Нарушение правила (инвентарь полон) — InventoryFullException.
    public void add(BaseItem item) {
        if (item == null) {
            // Ошибка программирования, а не правил предметной области.
            throw new IllegalArgumentException("cannot add null to '" + name + "'");
        }
        if (isFull()) {
            throw new InventoryFullException(name);
        }

        System.out.println("  '" + item.getName() + "' added to '" + name + "' ("
                + (items.size() + 1) + " of " + MAX_CAPACITY + ")");
        items.add(item);
    }

    // Кладёт глубокую копию предмета: копию делает сам предмет (copy()).
    public void addClone(BaseItem item) {
        if (isFull()) {
            throw new InventoryFullException(name);
        }
        items.add(item.copy());
    }

    // Изымает один предмет (например, израсходованный расходник).
    // Возвращает, был ли такой предмет в инвентаре. Предметы различаются по инвентарному номеру.
    public boolean remove(BaseItem item) {
        return items.removeIf(owned -> owned.getItemNumber() == item.getItemNumber());
    }

    public int getSize() {
        return items.size();
    }

    // Полиморфизм: describe() выбирается по фактическому типу предмета.
    public void printContents() {
        System.out.println("Inventory '" + name + "' contains " + items.size() + " of " + MAX_CAPACITY + ":");
        items.forEach(item -> System.out.println("  - " + item.describe()));
    }

    // Описания предметов, в названии которых встречается подстрока query.
    public List<String> findByName(String query) {
        // Stream ленив: фильтр и преобразование выполняются только при toList().
        return items.stream()
                .filter(item -> item.getName().contains(query))
                .map(BaseItem::describe)
                .toList();
    }

    /**
     * Перегрузка: имя действия одно — «найти», а ключи поиска разные.
     * Версия выбирается при компиляции по типу аргумента, а не во время работы.
     * Если предмета нет — null.
     */

    // Поиск по названию (точное совпадение).
    public BaseItem find(String itemName) {
        // findFirst возвращает Optional; orElse(null) даёт null, если ничего не нашлось.
        return items.stream()
                .filter(item -> item.getName().equals(itemName))
                .findFirst()
                .orElse(null);
    }

    // Поиск по инвентарному номеру.
    public BaseItem find(int itemNumber) {
        return items.stream()
                .filter(item -> item.getItemNumber() == itemNumber)
                .findFirst()
                .orElse(null);
    }

    // Сортирует предметы по названию: у BaseItem есть compareTo по названию (Comparable).
    public void sortByName() {
        items.sort(null);   // null — «сравнивай естественным порядком», как {} в C++
        System.out.println("Inventory '" + name + "' is sorted by name");
    }

    // Подборка без передачи владения: новая коллекция со ссылками на те же предметы.
    public List<BaseItem> items() {
        return List.copyOf(items);
    }

    // Убирает предметы без эффекта (0 раундов) и возвращает, сколько их было.
    public int removeWithoutEffect() {
        int before = items.size();
        items.removeIf(item -> item.getEffect().getDuration() == 0);
        return before - items.size();
    }

    // Убирает предметы, для которых предикат возвращает true, и возвращает, сколько их было.
    public int removeIf(Predicate<BaseItem> predicate) {
        int before = items.size();
        items.removeIf(predicate);
        return before - items.size();
    }
}
