package combat;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.LinkedList;
import java.util.List;
import java.util.Map;
import java.util.TreeMap;
import java.util.function.Predicate;
import java.util.stream.Stream;

/**
 * Демонстрация ЛР 7 «Контейнеры, алгоритмы и лямбда-функции»: Java Collections Framework и Stream API.
 * В демонстрации нет ни одного ручного цикла: по коллекциям работают их методы и Stream API.
 */
public final class ContainersDemo {
    private ContainersDemo() {
    }

    private static void header(String title) {
        System.out.println("\n=== " + title + " ===");
    }

    /**
     * Вместо обобщённой лямбды C++ — [](const auto& container) {...} — обобщённый метод:
     * у лямбды в Java один конкретный тип параметра, параметр типа есть у метода и у класса.
     */
    private static <T> void printAll(String title, Iterable<T> items) {
        System.out.print(title);
        items.forEach(item -> System.out.print(item + "; "));
        System.out.println();
    }

    /** Строки для печати: у Gold свой describe(), а не автоматически созданный record-toString. */
    private static List<String> describeAll(List<Gold> amounts) {
        return amounts.stream().map(Gold::describe).toList();
    }

    public static void run() {
        // ---------- 1. Коллекции ----------
        // У каждой коллекции своя работа: ArrayList — предметы по номеру, массив — таблица постоянного размера,
        // LinkedList — очередь с удалением из середины, TreeMap — справочник «номер бойца → награда».
        header("1. Collections: ArrayList, array, LinkedList, TreeMap, subList");

        // ArrayList<BaseItem>: в инвентаре лежат объекты разных классов иерархии, и все они проходят
        // через ссылку на базовый класс. Коллекции Java хранят ссылки, поэтому умные указатели не нужны.
        Inventory stash = new Inventory("Stash");
        stash.add(new Weapon("Ice Axe", 12, new Effect("Freeze", 2)));
        stash.add(new Armor("Knight Armor", 12, new Effect("Protection", 5)));
        stash.add(new Consumable("Health Potion", 40, new Effect("Regeneration", 1)));
        stash.add(new Weapon("Wooden Sword", 1, new Effect("None", 0)));
        stash.add(new Weapon("Fire Sword", 15, new Effect("Bleeding", 3)));
        stash.printContents();

        // Массив Gold[]: награда за победу по рангу противника. Три значения, всегда три.
        printAll("array, reward by rank: ", describeAll(Arrays.asList(Rewards.BY_RANK)));
        System.out.println("reward for an elite opponent: " + Rewards.forRank(Rewards.Rank.ELITE).describe());

        // LinkedList<Integer>: очередь ходов — номера бойцов. Новый боец встаёт в конец,
        // а выходит из середины: у связного списка вставка и удаление в найденной позиции быстрые.
        LinkedList<Integer> turnOrder = new LinkedList<>(List.of(1, 2, 3));
        turnOrder.addFirst(5);      // герой действует первым
        turnOrder.addLast(4);       // опоздавший — в конец
        printAll("list, turn order: ", turnOrder);

        // TreeMap<Integer, Gold>: награда за победу по номеру противника.
        // Пары «ключ — значение», обход идёт по порядку ключей.
        TreeMap<Integer, Gold> bounties = new TreeMap<>(Map.of(3, new Gold(60), 1, new Gold(10)));
        bounties.put(2, new Gold(25));   // нет ключа — создаётся, есть — заменяется
        System.out.print("map, bounties: ");
        bounties.forEach((id, bounty) -> System.out.print("#" + id + " -> " + bounty.describe() + "; "));
        System.out.println();

        // subList — ближайший аналог std::span: представление части списка.
        // Одна функция total принимает и список, и массив, и часть списка.
        List<Gold> fines = new ArrayList<>(List.of(new Gold(15), new Gold(40), new Gold(5)));
        System.out.println("subList: total(list) = " + Rewards.total(fines).describe()
                + ", total(array) = " + Rewards.total(Arrays.asList(Rewards.BY_RANK)).describe()
                + ", total(first two of the list) = " + Rewards.total(fines.subList(0, 2)).describe());

        // ---------- 2. Алгоритмы: сортировка и поиск ----------
        // Алгоритмы в Java — методы коллекций и цепочки Stream API.
        // Условия поиска и правила сравнения передаются лямбда-выражениями.
        header("2. Algorithms: sort, indexOf, findFirst, min, max");

        // sort: инвентарь по названию. Правило сравнения — лямбда внутри sortByName.
        stash.sortByName();
        stash.printContents();

        // sort без компаратора берёт compareTo элементов — у Gold это упорядочение по сумме из ЛР 5.
        Collections.sort(fines);
        printAll("sort(fines) by compareTo: ", describeAll(fines));

        // Связный список сортируется тем же способом: Collections.sort вызывает List.sort.
        Collections.sort(turnOrder);
        printAll("Collections.sort(turnOrder): ", turnOrder);

        // find → indexOf: позиция элемента или -1. Боец 2 вышел из очереди.
        int position = turnOrder.indexOf(2);
        if (position >= 0) {
            turnOrder.remove(position);    // удаление из середины списка
        }
        printAll("indexOf(2) + remove: ", turnOrder);

        // find_if → stream().filter(...).findFirst(): внутри Inventory.find та же цепочка.
        System.out.println("find(\"Ice Axe\") by filter().findFirst(): " + stash.find("Ice Axe").describe());
        System.out.println("find(2) by filter().findFirst():          " + stash.find(2).describe());

        // Первая награда не меньше 20 gold. Условие поиска — лямбда.
        Gold firstBig = fines.stream()
                .filter(fine -> fine.compareTo(new Gold(20)) >= 0)
                .findFirst()
                .orElse(null);
        System.out.println("findFirst(fine >= 20 gold): "
                + (firstBig == null ? "not found" : firstBig.describe()));

        // min_element, max_element → Collections.min и stream().max: самая маленькая и самая большая награда.
        System.out.println("min(fines): " + Collections.min(fines).describe());
        System.out.println("max(fines): " + fines.stream().max(Gold::compareTo).orElseThrow().describe());

        // max по словарю: самый ценный противник. comparingByValue сравнивает значения пар.
        Map.Entry<Integer, Gold> mostValuable = bounties.entrySet().stream()
                .max(Map.Entry.comparingByValue())
                .orElseThrow();
        System.out.println("max(bounties): fighter #" + mostValuable.getKey()
                + ", bounty " + mostValuable.getValue().describe());
        // Проверить ключ, не создавая элемент: containsKey.
        System.out.println("bounties contains fighter 4: " + bounties.containsKey(4));

        // ---------- 3. Копирование, преобразование и ленивые потоки ----------
        header("3. copy, filter, map; streams are lazy");

        // copy: new ArrayList<>(...) — новая коллекция со ссылками на те же предметы.
        List<BaseItem> items = stash.items();
        System.out.println("copy: " + items.size() + " references to the items of the stash");

        // copy_if → filter(...).toList(): только экипируемые предметы. Условие фильтра — лямбда.
        List<BaseItem> equipable = items.stream().filter(item -> item instanceof Equipable).toList();
        System.out.println("filter: " + equipable.size() + " equipable of " + items.size());
        equipable.forEach(item -> System.out.println("  - " + item.describe()));

        // transform → map: удвоенные копии сумм.
        List<Gold> doubled = fines.stream().map(fine -> fine.times(2)).toList();
        printAll("map(fines * 2): ", describeAll(doubled));

        // Ленивость: поток ничего не вычисляет, пока не вызвана терминальная операция.
        Stream<BaseItem> checking = items.stream()
                .filter(item -> item instanceof Weapon)
                .peek(item -> System.out.println("  peek: '" + item.getName() + "'"));
        System.out.println("the stream is built, there are no 'peek' lines above");
        System.out.println("terminal operation count(): " + checking.count());
        // Поток обходится один раз: для следующего результата цепочка собирается заново.

        // views::filter + views::transform → цепочка stream().filter().map(): названия оружия.
        List<String> weaponNames = items.stream()
                .filter(item -> item instanceof Weapon)
                .map(BaseItem::getName)
                .toList();
        printAll("stream().filter(isWeapon).map(getName): ", weaponNames);

        // Та же цепочка внутри Inventory.findByName.
        System.out.println("stash.findByName(\"Sword\"):");
        stash.findByName("Sword").forEach(description -> System.out.println("  - " + description));

        // ---------- 4. Удаление ----------
        header("4. remove, removeIf");

        // Ссылки из подборок items и equipable после удаления не используются.
        int expired = stash.removeWithoutEffect();
        System.out.println("removeIf: removed " + expired + " item(s) without effect");
        stash.printContents();

        int potions = stash.removeIf(item -> item.getName().startsWith("Health"));
        System.out.println("removeIf: removed " + potions
                + " item(s) with a name starting with 'Health'");
        stash.printContents();

        fines.removeIf(fine -> fine.equals(new Gold(15)));
        printAll("fines.removeIf(15 gold): ", describeAll(fines));

        // remove(Object) удаляет элемент, равный заданному; remove(int) удалял бы по номеру,
        // поэтому число заворачивается в Integer.
        turnOrder.remove(Integer.valueOf(3));
        printAll("turnOrder.remove(3): ", turnOrder);

        // ---------- 5. sealed-интерфейс вместо std::variant ----------
        header("5. sealed interface Loot and switch");

        // Добыча бывает ровно одного из трёх видов, у каждого свои данные.
        List<Loot> drops = List.of(new Gold(25), new Experience(40), new ItemDrop("Fire Sword"), new Gold(60));
        printAll("loot: ", drops.stream().map(Loot::describe).toList());

        // switch по типу (Java 21): компилятор проверяет, что обработан каждый вариант, — как std::visit.
        // Лямбда не может изменить локальную переменную, поэтому результат копится в массиве из одного
        // элемента: сама переменная массива не меняется, меняется его содержимое.
        Gold[] lootGold = { new Gold(0) };
        int[] lootExperience = { 0 };
        List<String> droppedItems = new ArrayList<>();
        drops.forEach(loot -> {
            switch (loot) {
                case Gold gold -> lootGold[0] = lootGold[0].plus(gold);
                case Experience experience -> lootExperience[0] += experience.points();
                case ItemDrop item -> droppedItems.add(item.name());
            }
        });
        System.out.println("after switch: " + lootGold[0].describe() + ", " + lootExperience[0] + " XP"
                + ", items dropped: " + droppedItems.size() + " ('" + droppedItems.get(0) + "')");

        // ---------- 6. Захват переменных ----------
        header("6. Capture: effectively final, array holder, this");

        // Инвентарь изменился в разделе 4, поэтому подборка создаётся заново.
        List<BaseItem> left = stash.items();
        int threshold = 2;
        // Лямбда захватывает значение эффективно финальной переменной: копия на момент создания.
        Predicate<BaseItem> byValue = item -> item.getEffect().getDuration() > threshold;
        // Аналога захвату по ссылке нет. Ближе всего — массив-«ячейка»: лямбда захватывает ссылку
        // на массив и видит его текущее содержимое.
        int[] live = { 2 };
        Predicate<BaseItem> byReference = item -> item.getEffect().getDuration() > live[0];
        // threshold = 4;   // не скомпилируется: переменная, захваченная лямбдой, должна быть эффективно финальной
        live[0] = 4;        // содержимое массива менять можно: сама ссылка на него не меняется
        System.out.println("threshold is still " + threshold + ", live[0] is now " + live[0]);
        System.out.println("count with the captured threshold: " + left.stream().filter(byValue).count());
        System.out.println("count with the array holder:      " + left.stream().filter(byReference).count());

        // this: в методе класса лямбде нужно поле этого объекта — longEffectRounds.
        // Она читает его через this (в C++ — захват [this]).
        System.out.println("stash: anyMatch with this, effect longer than " + stash.getLongEffectRounds()
                + " rounds: " + stash.hasLongEffect());
        Inventory strict = new Inventory("Strict", 6);
        strict.add(new Armor("Knight Armor", 12, new Effect("Protection", 5)));
        System.out.println("strict: anyMatch with this, effect longer than " + strict.getLongEffectRounds()
                + " rounds: " + strict.hasLongEffect());

        // ---------- 7. Function в поле ----------
        header("7. Function<Fighter, Gold> in a field: RewardCalculator");

        Fighter loser = new Fighter(2, 80, 30, 1, 8, 3);
        // Объект поведения из ЛР 5: стиль атаки — класс-наследник AttackStyle со своими методами.
        loser.setAttackStyle(new CriticalAttack());
        System.out.println("behavior object (LR 5): attack style '" + loser.getAttackStyleName() + "'");

        // Function: правило награды — одна функция, она задаётся лямбдой при создании.
        // Награда за победу — удвоенная атака побеждённого.
        RewardCalculator rewards = new RewardCalculator(defeated -> new Gold(defeated.getAttack() * 2));
        System.out.println("rule 'twice the attack':       " + rewards.rewardFor(loser).describe());

        // Поведение заменяется другой лямбдой — по выводу видна смена поведения.
        // Эта лямбда захватывает переменную minimum по значению.
        Gold minimum = new Gold(30);
        rewards.setRule(defeated -> defeated.getAttack() >= minimum.amount()
                ? new Gold(defeated.getAttack())
                : minimum);
        System.out.println("rule 'not less than 30 gold': " + rewards.rewardFor(loser).describe());

        // ---------- 8. Обобщённых лямбд нет: обобщённый метод ----------
        header("8. No generic lambdas: a generic method instead");

        // Один обобщённый метод printAll печатает коллекции разных типов — так же,
        // как обобщённая лямбда с параметром auto в C++.
        printAll("ArrayList<Gold>:     ", describeAll(fines));
        printAll("array Gold[3]:       ", describeAll(Arrays.asList(Rewards.BY_RANK)));
        printAll("LinkedList<Integer>: ", turnOrder);
        printAll("described loot:      ", drops.stream().map(Loot::describe).toList());

        // Одинаковая обработка всех вариантов — instanceof-паттерн вместо обобщённой лямбды с if constexpr:
        // сумма есть только у золота.
        Gold[] paid = { new Gold(0) };
        drops.forEach(loot -> {
            if (loot instanceof Gold gold) {
                paid[0] = paid[0].plus(gold);
            }
        });
        System.out.println("gold in the loot, collected by one instanceof check: " + paid[0].describe());

        System.out.println("\n=== Program finished ===");
    }
}
