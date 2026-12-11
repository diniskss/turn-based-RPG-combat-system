package combat;

import java.util.ArrayList;
import java.util.List;

/**
 * Инвентарь: общее хранилище предметов свиты.
 * Содержит предметы и работает с ними только через ссылку на базовый класс.
 */
public class Inventory {
    /** Правило предметной области: в инвентаре не больше MAX_CAPACITY предметов. */
    public static final int MAX_CAPACITY = 8;

    private final String name;
    private final List<BaseItem> items = new ArrayList<>();

    public Inventory(String name) {
        this.name = name;
        System.out.println("[Inventory] Created inventory '" + name + "' (max " + MAX_CAPACITY + ")");
    }

    /** Проверка правила: инвентарь заполнен, добавить предмет нельзя. */
    public boolean isFull() {
        return items.size() >= MAX_CAPACITY;
    }

    /** Правило: в инвентаре не больше MAX_CAPACITY предметов. Нарушение — исключение. */
    public void add(BaseItem item) {
        if (isFull()) {
            throw new InventoryFullException(name);
        }
        if (item == null) {
            // Ошибка программирования, а не правил предметной области.
            throw new IllegalArgumentException("cannot add null to '" + name + "'");
        }

        items.add(item);
        System.out.println("[Inventory] '" + item.getName() + "' added to '" + name + "'");
    }

    /** Кладёт глубокую копию предмета: копию делает сам предмет (copy()). */
    public void addClone(BaseItem item) {
        if (isFull()) {
            throw new InventoryFullException(name);
        }

        items.add(item.copy());
        System.out.println("[Inventory] clone of '" + item.getName() + "' added to '" + name + "'");
    }

    public int getSize() {
        return items.size();
    }

    /** Полиморфизм: describe() выбирается по фактическому типу предмета. */
    public void printContents() {
        System.out.println("[Inventory] '" + name + "' contains " + items.size() + " of " + MAX_CAPACITY + ":");
        for (BaseItem item : items) {
            // Ссылка на базовый класс: describe() вызывается у наследника
            System.out.println("  - " + item.describe());
        }
    }

    /** Описания предметов, в названии которых встречается подстрока query. */
    public List<String> findByName(String query) {
        List<String> found = new ArrayList<>();
        for (BaseItem item : items) {
            // indexOf: позиция подстроки в названии или -1, если её нет.
            if (item.getName().indexOf(query) >= 0) {
                found.add(item.describe());
            }
        }
        return found;
    }

    /**
     * Перегрузка: имя действия одно — «найти», а ключи поиска разные.
     * Версия выбирается при компиляции по типу аргумента, а не во время работы.
     * Если предмета нет — null.
     */

    /** Поиск по названию (точное совпадение). */
    public BaseItem find(String name) {
        for (BaseItem item : items) {
            // equals сравнивает содержимое строк, == сравнивал бы ссылки.
            if (item.getName().equals(name)) {
                return item;
            }
        }
        return null;
    }

    /** Поиск по инвентарному номеру. */
    public BaseItem find(int itemNumber) {
        for (BaseItem item : items) {
            if (item.getItemNumber() == itemNumber) {
                return item;
            }
        }
        return null;
    }

    /** Сортирует предметы по названию: работает стандартный Comparable предметов. */
    public void sortByName() {
        items.sort(BaseItem::compareTo);
        System.out.println("[Inventory] '" + name + "' sorted by name");
    }
}
