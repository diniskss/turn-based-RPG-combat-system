package combat;

/**
 * Демонстрация ЛР 6 «Статический полиморфизм» на классах проекта.
 * Пока готов раздел 1: перегрузка методов.
 */
public final class StaticPolymorphismDemo {
    private StaticPolymorphismDemo() {
    }

    private static void header(String title) {
        System.out.println("\n=== " + title + " ===");
    }

    public static void run() {
        // ---------- 1. Перегрузка методов ----------
        // У двух методов одно имя find, но разные параметры.
        // Какой из них вызвать, компилятор решает по типу аргумента ещё до запуска программы.
        header("1. Overloading: Inventory.find by name and by item number");
        Inventory stash = new Inventory("Stash");
        stash.add(new Weapon("Ice Axe", 12, new Effect("Freeze", 2)));
        stash.add(new Armor("Knight Armor", 12, new Effect("Protection", 2)));
        stash.add(new Consumable("Health Potion", 40, new Effect("Regeneration", 2)));

        BaseItem byName = stash.find("Knight Armor");   // аргумент — строка: поиск по названию
        BaseItem byNumber = stash.find(1);              // аргумент — число: поиск по номеру
        System.out.println("find(\"Knight Armor\"): " + byName.describe());
        System.out.println("find(1):             " + byNumber.describe());

        // Тип аргумента решает, а не значение: "1" — это название,
        // и предмета с таким названием в инвентаре нет.
        System.out.println("find(\"1\"): " + (stash.find("1") == null ? "not found" : "found")
                + ", \"1\" is treated as a name");

        System.out.println("\n=== Program finished ===");
    }
}
