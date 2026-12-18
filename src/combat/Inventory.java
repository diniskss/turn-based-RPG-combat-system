package combat;

import java.util.ArrayList;
import java.util.List;
import java.util.function.Predicate;

/**
 * Инвентарь: общее хранилище предметов свиты.
 * Содержит предметы и работает с ними только через ссылку на базовый класс.
 *
 * Коллекция — ArrayList&lt;BaseItem&gt;: в нём лежат объекты разных классов иерархии
 * (Weapon, Armor, Consumable), и все они проходят через ссылку на базовый класс.
 * ArrayList выбран потому, что предметы добавляются в конец и к ним обращаются по номеру —
 * обе операции быстрые. Ручных циклов по предметам нет: поиск, сортировку, печать и удаление
 * делают методы коллекций и Stream API.
 */
public class Inventory {
    /** Правило предметной области: в инвентаре не больше MAX_CAPACITY предметов. */
    public static final int MAX_CAPACITY = 8;

    /** Порог «долгого» эффекта, если для инвентаря не задан другой. */
    public static final int DEFAULT_LONG_EFFECT_ROUNDS = 3;

    private final String name;
    private final List<BaseItem> items = new ArrayList<>();

    /** Правило предметной области: эффект дольше этого числа раундов считается долгим. */
    private final int longEffectRounds;

    public Inventory(String name) {
        this(name, DEFAULT_LONG_EFFECT_ROUNDS);   // this(...) — другой конструктор этого же класса
    }

    /** longEffectRounds — порог долгого эффекта для этого инвентаря. */
    public Inventory(String name, int longEffectRounds) {
        this.name = name;
        this.longEffectRounds = Math.max(0, longEffectRounds);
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

    /** Порог долгого эффекта этого инвентаря. */
    public int getLongEffectRounds() {
        return longEffectRounds;
    }

    /** Полиморфизм: describe() выбирается по фактическому типу предмета. */
    public void printContents() {
        System.out.println("[Inventory] '" + name + "' contains " + items.size() + " of " + MAX_CAPACITY + ":");
        // Ручной цикл печати заменён forEach: describe() вызывается у наследника (ссылка на базовый класс).
        items.forEach(item -> System.out.println("  - " + item.describe()));
    }

    /** Описания предметов, в названии которых встречается подстрока query. */
    public List<String> findByName(String query) {
        // Stream ленив: фильтр и преобразование выполняются только при toList().
        // contains: входит ли подстрока в название (в C++ — find и npos).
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

    /** Поиск по названию (точное совпадение). */
    public BaseItem find(String name) {
        // findFirst возвращает Optional; orElse(null) даёт null, если ничего не нашлось.
        // equals сравнивает содержимое строк, == сравнивал бы ссылки.
        return items.stream()
                .filter(item -> item.getName().equals(name))
                .findFirst()
                .orElse(null);
    }

    /** Поиск по инвентарному номеру. */
    public BaseItem find(int itemNumber) {
        return items.stream()
                .filter(item -> item.getItemNumber() == itemNumber)
                .findFirst()
                .orElse(null);
    }

    /** Сортирует предметы по названию. */
    public void sortByName() {
        // Правило сравнения — лямбда: сравниваются названия, а не сами предметы.
        items.sort((left, right) -> left.getName().compareTo(right.getName()));
        System.out.println("[Inventory] '" + name + "' sorted by name");
    }

    /**
     * Подборка предметов: новая коллекция со ссылками на те же предметы.
     * Удаление предметов инвентарём её не меняет, но ссылки из старой подборки
     * на удалённые предметы больше не нужны — создайте подборку заново.
     */
    public List<BaseItem> items() {
        return new ArrayList<>(items);
    }

    /** Есть ли предмет с долгим эффектом (дольше longEffectRounds раундов). */
    public boolean hasLongEffect() {
        // Лямбде нужно поле этого объекта — longEffectRounds: она читает его через this,
        // как лямбда с захватом [this] в C++.
        return items.stream().anyMatch(item -> item.getEffect().getDuration() > longEffectRounds);
    }

    /** Убирает предметы без эффекта (0 раундов) и возвращает, сколько их было. */
    public int removeWithoutEffect() {
        // removeIf — аналог remove_if + erase: удаляет элементы, для которых предикат вернул true.
        int before = items.size();
        items.removeIf(item -> item.getEffect().getDuration() == 0);
        return before - items.size();
    }

    /** Убирает предметы, для которых предикат возвращает true, и возвращает, сколько их было. */
    public int removeIf(Predicate<BaseItem> predicate) {
        int before = items.size();
        items.removeIf(predicate);
        return before - items.size();
    }
}
