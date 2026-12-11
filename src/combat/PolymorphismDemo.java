package combat;

import java.util.ArrayList;
import java.util.List;

/**
 * Демонстрация ЛР 5 «Полиморфизм» на классах проекта:
 * интерфейс, множественное наследование, раннее и позднее связывание,
 * проверка типа (instanceof), конфигурирование и исключения с finally.
 */
public final class PolymorphismDemo {
    private PolymorphismDemo() {
    }

    private static void header(String title) {
        System.out.println("\n=== " + title + " ===");
    }

    /** Функция работает через интерфейс и не знает конкретных классов предметов. */
    private static void equipTo(Fighter bearer, Equipable item) {
        item.equip(bearer);
    }

    /** Проверка типа во время выполнения: экипировать можно только реализацию Equipable. */
    private static void tryEquip(Fighter bearer, BaseItem item) {
        if (item instanceof Equipable equipable) {
            System.out.println("'" + item.getName() + "' implements Equipable, equipping");
            equipable.equip(bearer);
        } else {
            System.out.println("'" + item.getName() + "' does not implement Equipable,"
                    + " it cannot be equipped");
        }
    }

    public static void run() {
        Fighter hero = new Fighter(1, 100, 50, 1, 10, 5);
        Fighter enemy = new Fighter(2, 80, 30, 1, 8, 3);

        // ---------- 1. Интерфейс ----------
        header("1. Interface Equipable: a function works through the contract");
        Weapon sword = new Weapon("Fire Sword", 15, new Effect("Bleeding", 3));
        Armor plate = new Armor("Knight Armor", 12, new Effect("Protection", 2));
        equipTo(hero, sword);   // Weapon выполняет контракт
        equipTo(hero, plate);   // Armor выполняет тот же контракт

        // ---------- 2. Множественное наследование ----------
        header("2. Inheritance: BaseItem + the interface Equipable");
        BaseItem asBase = sword;
        Equipable asInterface = sword;
        System.out.println("Weapon extends BaseItem and implements Equipable:");
        System.out.println("  asBase == (BaseItem) asInterface: " + (asBase == (BaseItem) asInterface)
                + " (same object)");
        BaseItem consumable = new Consumable("Health Potion", 40, new Effect("Regeneration", 2));
        System.out.println("  Consumable is Equipable: " + (consumable instanceof Equipable));

        // ---------- 3. Раннее и позднее связывание ----------
        header("3. Early and late binding in Java");
        BaseItem item = new Weapon("Ice Axe", 12, new Effect("Freeze", 2));
        // Позднее связывание: все обычные методы виртуальны, версия выбирается по типу объекта.
        System.out.println("item.getKind():    '" + item.getKind() + "' (late binding: Weapon version)");
        // Раннее связывание в Java дают static-методы: версия выбирается при компиляции
        // по имени класса, а не по типу объекта в переменной.
        System.out.println("Weapon.category(): '" + Weapon.category() + "' (early binding: static)");
        System.out.println("item.getClass():   '" + item.getClass().getSimpleName() + "' (real class)");

        // ---------- 4. Проверка типа во время выполнения ----------
        header("4. instanceof: only Equipable items can be equipped");
        tryEquip(hero, item);
        Consumable potion = new Consumable("Health Potion", 40, new Effect("Regeneration", 2));
        tryEquip(hero, potion);   // Consumable не реализует интерфейс

        // Стандартный интерфейс Comparable: сортировка по названию.
        List<BaseItem> items = new ArrayList<>();
        items.add(new Weapon("Fire Sword", 15, new Effect("Bleeding", 3)));
        items.add(new Armor("Knight Armor", 12, new Effect("Protection", 2)));
        items.add(new Consumable("Mana Potion", 30, new Effect("Clarity", 1)));
        items.sort(BaseItem::compareTo);   // сортировка знает только о Comparable
        System.out.println("Items sorted by name (Comparable):");
        for (BaseItem entry : items) {
            System.out.println("  - " + entry.describe());
        }

        // ---------- 5. Конфигурирование ----------
        header("5. Configuration: the attack behavior is another object");
        System.out.println("style at creation: '" + hero.getAttackStyleName() + "' (static configuration)");
        hero.attack(enemy);    // NormalAttack: урон равен атаке
        hero.setAttackStyle(new CriticalAttack());
        hero.attack(enemy);    // CriticalAttack: двойной урон
        System.out.println("style after replacement: '" + hero.getAttackStyleName() + "'");

        // ---------- 6. Исключения ----------
        header("6. Exceptions: violations of domain rules");
        hero.learnSpell("Fireball", 20);
        // Успешное действие и нарушение правила «маны не хватает»; finally при любом исходе.
        // Маны 50, стоимость 20: первые два каста успешны, третий создаёт исключение.
        try {
            hero.castSpell(0);
            hero.castSpell(0);
            hero.castSpell(0);   // мана кончилась: NotEnoughManaException
        } catch (NotEnoughManaException e) {   // частный тип — первым
            System.out.println("caught NotEnoughManaException: " + e.getMessage());
        } catch (CombatException e) {          // общий для предметной области
            System.out.println("caught CombatException: " + e.getMessage());
        } finally {
            System.out.println("[BattleLog] attempt recorded (finally runs either way)");
        }

        // Нарушение правила «величина должна быть положительной».
        try {
            hero.restoreHealth(-5);
        } catch (InvalidAmountException e) {   // частный тип — первым
            System.out.println("caught InvalidAmountException: " + e.getMessage());
        } catch (CombatException e) {
            System.out.println("caught CombatException: " + e.getMessage());
        } finally {
            System.out.println("[BattleLog] attempt recorded (finally runs either way)");
        }
        hero.restoreHealth(10);   // корректное значение: исключения нет

        // Нарушение правила «инвентарь не больше MAX_CAPACITY».
        Inventory stash = new Inventory("Stash");
        stash.add(new Consumable("Mana Potion", 30, new Effect("Clarity", 1)));
        try {
            while (!stash.isFull()) {
                stash.add(new Consumable("Small Potion", 5, new Effect("None", 0)));
            }
            stash.add(new Weapon("Spare Sword", 1, new Effect("None", 0)));
        } catch (InventoryFullException e) {   // частный тип — первым
            System.out.println("caught InventoryFullException: " + e.getMessage()
                    + " (the spare item stays with the caller)");
        } catch (CombatException e) {
            System.out.println("caught CombatException: " + e.getMessage());
        } finally {
            System.out.println("[BattleLog] attempt recorded (finally runs either way)");
        }

        // Ошибка программирования (null) — IllegalArgumentException, перехват общего RuntimeException.
        Inventory pocket = new Inventory("Pocket");
        try {
            pocket.add(null);
        } catch (CombatException e) {
            System.out.println("caught CombatException: " + e.getMessage());
        } catch (RuntimeException e) {         // самый общий — последним
            System.out.println("caught RuntimeException: " + e.getMessage());
        } finally {
            System.out.println("[BattleLog] attempt recorded (finally runs either way)");
        }

        System.out.println("\n=== Program finished ===");
    }
}
