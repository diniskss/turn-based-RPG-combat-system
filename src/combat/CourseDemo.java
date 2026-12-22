package combat;

import java.util.ArrayList;
import java.util.List;

/**
 * Демонстрация курсового проекта: ядро пошаговой боевой системы.
 * Снаряжение свиты и инвентарь, бой с отказами и оба исхода боя.
 * Та же последовательность действий, что и в course_demo.cpp.
 */
public final class CourseDemo {
    private CourseDemo() {
    }

    // Выполнить действие игрока и показать отказ, если нарушено правило.
    // Нарушение правил боя — исключение CombatException; неверный запрос (например,
    // надеть зелье) — IllegalArgumentException. В обоих случаях ресурсы не меняются.
    private static void attempt(String title, Runnable action) {
        System.out.println("> " + title);
        try {
            action.run();
        } catch (CombatException e) {
            System.out.println("  REFUSED: " + e.getMessage());
        } catch (IllegalArgumentException e) {
            System.out.println("  REJECTED: " + e.getMessage());
        }
    }

    // Проверка правил после каждого раунда:
    //   1) поверженный боец не имеет очков действия;
    //   2) здоровье и мана в пределах от нуля до максимума;
    //   6) очки действия не отрицательны.
    private static boolean rulesHold(List<Fighter> fighters) {
        return fighters.stream().allMatch(fighter ->
                fighter.getHealth() >= 0 && fighter.getHealth() <= fighter.getMaxHealth()
                && fighter.getMana() >= 0 && fighter.getMana() <= fighter.getMaxMana()
                && fighter.getActionPoints() >= 0
                && (!fighter.isDefeated() || fighter.getActionPoints() == 0));
    }

    private static void checkRules(List<Fighter> fighters) {
        System.out.println("Rules 1, 2, 6 after the round: "
                + (rulesHold(fighters) ? "hold for every fighter" : "BROKEN"));
    }

    private static BaseItem weapon(String name, int bonus) {
        return new Weapon(name, bonus, new Effect("None", 0));
    }

    private static BaseItem armor(String name, int bonus) {
        return new Armor(name, bonus, new Effect("None", 0));
    }

    private static BaseItem potion(String name, int heal) {
        return new Consumable(name, heal, new Effect("None", 0));
    }

    // Варианты использования «Снарядить свиту» и «Вести инвентарь»:
    // предметы разных классов в одном инвентаре, поиск, экипировка и отказы.
    private static void prepareSuite(Suite suite, Fighter knight, Fighter mage, Fighter rogue) {
        // Свита владеет одним инвентарём. Предметы разных классов лежат в одной коллекции.
        Inventory inventory = suite.getInventory();
        inventory.add(weapon("Iron Sword", 4));
        inventory.add(weapon("Oak Staff", 2));
        inventory.add(armor("Iron Armor", 2));
        inventory.add(armor("Leather Armor", 1));
        inventory.add(potion("Health Potion", 30));
        inventory.add(potion("Health Potion", 30));
        inventory.add(new Weapon());                 // Wooden Sword
        inventory.add(new Armor());                  // Cloth Shirt

        // Правило: в инвентаре не больше MAX_CAPACITY предметов.
        System.out.println("Inventory is full: " + inventory.isFull());
        attempt("add a ninth item to the full inventory", () -> inventory.add(potion("Ninth Potion", 10)));
        System.out.println("Items in the inventory after the refusal: " + inventory.getSize());
        System.out.println();

        inventory.sortByName();
        inventory.printContents();

        // Поиск: по названию, по инвентарному номеру и по подстроке.
        System.out.println("Find(\"Oak Staff\"): " + inventory.find("Oak Staff").describe());
        System.out.println("Find(2): " + inventory.find(2).describe());
        System.out.println("FindByName(\"Potion\"): " + inventory.findByName("Potion").size() + " item(s)");
        System.out.println("Find(\"No such item\"): " + inventory.find("No such item"));
        System.out.println();

        // Снаряжение: оружие и броня надеваются ровно на одного бойца, в слоте — один предмет.
        knight.equip(inventory.find("Iron Sword"));
        knight.equip(inventory.find("Iron Armor"));
        mage.equip(inventory.find("Oak Staff"));
        rogue.equip(inventory.find("Leather Armor"));
        System.out.println();
        attempt("equip a second weapon (Wooden Sword) on the knight",
                () -> knight.equip(inventory.find("Wooden Sword")));
        attempt("equip a potion", () -> knight.equip(inventory.find("Health Potion")));

        // Инвентарь: выбросить ненужное.
        System.out.println();
        System.out.println("Removed useless items: " + inventory.removeIf(item -> item.getName().equals("Wooden Sword")));
        inventory.printContents();
        suite.inspect();
    }

    // Сценарии 1–3 задания 2: ход союзного бойца, отказ в действии, расходник; победа свиты.
    private static void winBattle() {
        Fighter knight = new Fighter(1, 80, 10, 12, 5, "Earthquake", 15, 12);
        Fighter mage = new Fighter(2, 50, 20, 6, 2, "Frost Bolt", 8, 9, new Effect("Weaken", 2, -4));
        Fighter rogue = new Fighter(3, 60, 15, 9, 3, "Backstab", 6, 7);
        Fighter brute = new Fighter(4, 45, 0, 14, 2, "Roar", 10, 6);
        Fighter boss = new Fighter(5, 60, 0, 8, 4, "Smash", 10, 6);

        Suite suite = new Suite("Allies");
        suite.addFighter(knight);
        suite.addFighter(mage);
        suite.addFighter(rogue);

        System.out.println("===== 1. Use cases \"Equip the suite\" and \"Keep the inventory\" =====");
        prepareSuite(suite, knight, mage, rogue);

        System.out.println();
        System.out.println("===== 2. Use case \"Fight a battle\": the suite wins =====");
        // Динамическое конфигурирование: у предводителя противников двойной удар.
        boss.setAttackStyle(new CriticalAttack());

        List<Fighter> everyone = List.of(knight, mage, rogue, brute, boss);
        Battle battle = new Battle("Duel", suite, List.of(brute, boss));
        battle.printStatus();

        for (int round = 1; round <= 10 && !battle.isOver(); round++) {
            battle.startRound();

            if (round == 1) {
                battle.attack(rogue, boss);

                // Сценарий 2: отказ в выполнении действия — маны меньше стоимости заклинания.
                // Мана и очко действия остаются неизрасходованными.
                System.out.println("  knight before the attempt: mana " + knight.getMana()
                        + ", AP " + knight.getActionPoints());
                attempt("the knight casts Earthquake (cost 15, mana 10)", () -> battle.castSpell(knight, brute));
                System.out.println("  knight after the attempt:  mana " + knight.getMana()
                        + ", AP " + knight.getActionPoints());

                // Сценарий 1, шаги 2–6: базовая атака и заклинание с отрицательным эффектом.
                battle.attack(knight, brute);
                battle.castSpell(mage, boss);
            } else if (round == 2) {
                attempt("use an item that is not in the inventory", () -> battle.useItem("Elixir", mage));

                // Сценарий 3: расходник — здоровье восстанавливается не выше максимума,
                // из инвентаря изымается ровно один экземпляр.
                System.out.println("  potions before: " + suite.getInventory().findByName("Potion").size());
                battle.useItem("Health Potion", mage);
                System.out.println("  potions after:  " + suite.getInventory().findByName("Potion").size());

                battle.attack(knight, boss);
                battle.attack(rogue, boss);
            } else if (round == 3) {
                battle.attack(knight, boss);
                battle.attack(mage, boss);
                battle.attack(rogue, boss);
            } else if (round == 4) {
                battle.attack(knight, boss);

                // Цель повержена: действие отклоняется, очко действия не тратится.
                System.out.println("  rogue AP before the attempt: " + rogue.getActionPoints());
                attempt("the rogue attacks the defeated boss", () -> battle.attack(rogue, boss));
                System.out.println("  rogue AP after the attempt:  " + rogue.getActionPoints());

                battle.attack(rogue, brute);
                battle.useItem("Health Potion", mage);
            } else {
                battle.attack(knight, brute);
                battle.attack(mage, brute);
                battle.attack(rogue, brute);
            }

            // Правило 6: у бойца не осталось очков действия.
            attempt("the knight acts a second time in the same round", () -> battle.attack(knight, brute));

            // Ход переходит к противникам.
            battle.passTurn();
            checkRules(everyone);
        }

        System.out.println();
        System.out.println("Battle is over after " + battle.getRound() + " round(s). Winner: "
                + (battle.winner() == Side.ALLIES ? "the suite" : "the enemies"));
        suite.getInventory().printContents();
    }

    // Тот же цикл боя, но свита гибнет: исход боя — поражение.
    private static void loseBattle() {
        System.out.println();
        System.out.println("===== 3. The same cycle, another outcome: the suite loses =====");

        Fighter loner = new Fighter(1, 20, 0, 5, 0, "Kick", 5, 3);
        Fighter wolf1 = new Fighter(2, 30, 0, 10, 0, "Bite", 5, 4);
        Fighter wolf2 = new Fighter(3, 30, 0, 10, 0, "Bite", 5, 4);

        Suite suite = new Suite("Loner");
        suite.addFighter(loner);
        Battle battle = new Battle("Ambush", suite, List.of(wolf1, wolf2));

        battle.startRound();
        battle.attack(loner, wolf1);
        battle.passTurn();

        System.out.println();
        System.out.println("Battle is over: " + battle.isOver()
                + ". Winner: " + (battle.winner() == Side.ENEMIES ? "the enemies" : "the suite"));
        suite.inspect();

        // Правило 1: поверженный боец не получает очков действия и не действует.
        System.out.println("A defeated fighter is granted an action point: " + loner.grantActionPoints(1));
        try {
            battle.startRound();
        } catch (IllegalStateException e) {
            System.out.println("A finished battle cannot go on: " + e.getMessage());
        }
    }

    public static void run() {
        winBattle();
        loseBattle();
    }
}
