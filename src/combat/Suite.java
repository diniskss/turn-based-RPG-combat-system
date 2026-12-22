package combat;

import java.util.ArrayList;
import java.util.List;

/**
 * Свита: отряд союзных бойцов, подконтрольных игроку.
 * Состоит из бойцов (агрегация: бойцы существуют сами по себе)
 * и владеет одним инвентарём (композиция: без свиты общий инвентарь не имеет смысла).
 */
public class Suite {
    private final String name;

    // Агрегация: свита хранит ссылки на бойцов, роспуск свиты бойцов не уничтожает.
    private final List<Fighter> fighters = new ArrayList<>();

    // Композиция: инвентарь принадлежит одной свите.
    private final Inventory inventory;

    public Suite(String name) {
        this.name = name;
        this.inventory = new Inventory("Stash of " + name);
    }

    public String getName() {
        return name;
    }

    // Добавление внешнего бойца (агрегация).
    public void addFighter(Fighter fighter) {
        if (fighter == null) {
            throw new IllegalArgumentException("cannot add a null fighter to '" + name + "'");
        }
        fighters.add(fighter);
    }

    // Бойцы свиты в порядке добавления.
    public List<Fighter> getFighters() {
        return List.copyOf(fighters);
    }

    // Инвентарь свиты.
    public Inventory getInventory() {
        return inventory;
    }

    // Начало раунда: каждый неповерженный боец получает очко действия.
    public void startRound() {
        fighters.forEach(Fighter::beginRound);
        fighters.forEach(fighter -> fighter.grantActionPoints(1));
    }

    // Свита повержена, если повержены все её бойцы.
    public boolean isDefeated() {
        return fighters.stream().allMatch(Fighter::isDefeated);
    }

    // Содержательный метод: проверка состояния отряда.
    public void inspect() {
        System.out.println("Suite '" + name + "': " + fighters.size() + " fighter(s)");
        fighters.forEach(fighter -> System.out.println("  " + fighter.describe()));
    }
}
