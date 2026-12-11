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

        // ---------- 3. Друзей нет: печать и доступ в пределах пакета ----------
        header("3. No friends: describe() for printing, package access for sharing");
        // Печать предмета в Java — обычный метод: describe() (ЛР 3) или toString().
        // Ни оператора <<, ни друга класса в Java нет.
        System.out.println("through the base reference: " + byNumber.describe());
        // Ближайший аналог друга — член без модификатора: он виден всем классам пакета combat.
        // Показан в разделе 5: метод takeAllFrom читает поле items чужого арсенала.

        // ---------- 4. Обобщённый метод ----------
        // Формула одна, а типы аргументов разные: int и double.
        // Ограничение T extends Number разрешает вызывать методы Number (doubleValue).
        header("4. Generic method hitChance (T extends Number)");
        System.out.println("int:    attack 37   vs defense 12  : "
                + CombatMath.hitChance(37, 12) + "% (int is boxed into Integer)");
        System.out.println("double: attack 37.5 vs defense 12.5: "
                + CombatMath.hitChance(37.5, 12.5) + "%");
        // В C++ вызов с разными типами не компилировался: T не выводится однозначно.
        // В Java он проходит: компилятор подбирает общий тип Number.
        System.out.println("mixed:  attack 37   vs defense 12.5: "
                + CombatMath.hitChance(37, 12.5) + "% (T becomes Number)");
        // Строка не подходит под ограничение Number: такой вызов не скомпилируется.
        // CombatMath.hitChance("37", "12");

        // ---------- 5. Обобщённый класс ----------
        // Класс с параметром T: ограничение T extends Equipable разрешает класть только экипируемое.
        header("5. Generic class Arsenal<T extends Equipable>");
        Arsenal<Weapon> weapons = new Arsenal<>("Weapons");
        weapons.add(new Weapon("Fire Sword", 15, new Effect("Bleeding", 3)));
        weapons.add(new Weapon("Wooden Sword", 1, new Effect("None", 0)));
        Arsenal<Armor> armors = new Arsenal<>("Armors");
        armors.add(new Armor("Knight Armor", 12, new Effect("Protection", 2)));

        // Тип известен точно: weapons.get(0) — это Weapon, метод оружия доступен без проверки типа.
        System.out.println("weapons.get(0): " + weapons.get(0).describe()
                + " (attack bonus " + weapons.get(0).getAttackBonus() + ")");
        System.out.println("armors.get(0): " + armors.get(0).describe());

        // Обычные методы: и add, и equipAll работают с типом T, заданным при создании арсенала.
        Fighter hero = new Fighter(1, 100, 50, 1, 37, 12);
        weapons.equipAll(hero);   // контракт Equipable: каждый предмет надевается сам
        armors.equipAll(hero);

        // Общий арсенал: T — сам интерфейс. Обобщённый метод takeAllFrom забирает предметы
        // из арсеналов с более узким типом (его параметр U — наследник T).
        Arsenal<Equipable> general = new Arsenal<>("General");
        general.takeAllFrom(weapons);   // U = Weapon — наследник Equipable
        general.takeAllFrom(armors);    // U = Armor
        System.out.println("general: " + general.getSize() + ", weapons: " + weapons.getSize()
                + ", armors: " + armors.getSize());

        // Поле items без модификатора: любой класс пакета combat читает его напрямую.
        System.out.println("package access: the demo reads general.items: "
                + general.items.size() + " items");

        // Две строки, которые не компилируются:
        // weapons.takeAllFrom(general);   // U = Equipable не наследник Weapon
        // Arsenal<Consumable> potions = new Arsenal<>("Potions");   // Consumable не реализует Equipable

        System.out.println("\n=== Program finished ===");
    }
}
