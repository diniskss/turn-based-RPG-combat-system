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

        // ---------- 2. Методы вместо операторов ----------
        // В Java нельзя написать purse + reward: операторы для своих классов не перегружаются.
        // Вместо этого у класса Gold есть методы plus и times.
        header("2. No operator overloading: Gold has plus and times methods");
        Gold reward = new Gold(25);                     // награда за одну победу
        Gold bonus = new Gold(10);
        Gold earned = reward.times(3).plus(bonus);      // 75 + 10 = 85
        System.out.println("reward.times(3).plus(bonus): " + earned.describe());

        Gold purse = new Gold(100);
        purse = purse.plus(earned);   // record нельзя изменить: плюс возвращает новую сумму
        System.out.println("purse after reward: " + purse.describe());

        Gold price = new Gold(185);
        // compareTo вместо операторов сравнения: он возвращает отрицательное число, ноль или положительное.
        System.out.println("purse >= price (enough gold): " + (purse.compareTo(price) >= 0));
        System.out.println("purse equals new Gold(185):     " + purse.equals(new Gold(185)));
        System.out.println("purse < price:                   " + (purse.compareTo(price) < 0));

        // equals — из ЛР 4: оружие равно, если совпадают название, эффект и бонус атаки.
        Weapon axe = new Weapon("Ice Axe", 12, new Effect("Freeze", 2));
        Weapon twin = new Weapon("Ice Axe", 12, new Effect("Freeze", 2));
        Weapon starter = new Weapon();
        System.out.println("axe.equals(twin) (same name, effect and bonus): " + axe.equals(twin));
        System.out.println("axe.equals(starter): " + axe.equals(starter));
        System.out.println("!axe.equals(starter): " + !axe.equals(starter));

        System.out.println("\n=== Program finished ===");
    }
}
