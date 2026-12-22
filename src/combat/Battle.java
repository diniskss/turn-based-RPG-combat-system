package combat;

import java.util.Comparator;
import java.util.List;

/**
 * Бой: пошаговое сражение свиты с отрядом противников.
 * Ведёт бой по раундам: начисляет очки действия, выполняет действия сторон,
 * передаёт ход и выявляет сторону-победителя.
 *
 * Правило очереди: в начале раунда право хода получают союзники.
 * Ход бойца — одно действие (базовая атака, заклинание или расходник),
 * за каждое выполненное действие списывается очко действия.
 */
public class Battle {
    // Сколько очков действия боец получает за раунд.
    public static final int POINTS_PER_ROUND = 1;

    private final String name;
    private int round = 0;
    private Side turn = Side.NONE;

    // Бой идёт между одной свитой и отрядом противников;
    // свита и бойцы живут и между боями, поэтому хранятся ссылки.
    private final Suite suite;
    private final List<Fighter> enemies;

    public Battle(String name, Suite suite, List<Fighter> enemies) {
        // Отряд противников состоит не менее чем из одного бойца — это данные боя, а не правило.
        if (enemies.isEmpty()) {
            throw new IllegalArgumentException("battle '" + name + "': no enemies");
        }
        this.name = name;
        this.suite = suite;
        this.enemies = List.copyOf(enemies);
        System.out.println("Battle '" + name + "': suite '" + suite.getName() + "' against "
                + enemies.size() + " enemy fighter(s)");
    }

    /**
     * Начало раунда: номер раунда растёт, обе стороны получают очки действия,
     * ход переходит к союзникам.
     */
    public void startRound() {
        if (isOver()) {
            throw new IllegalStateException("battle '" + name + "' is over");
        }

        round++;
        System.out.println();
        System.out.println("--- Round " + round + " ---");

        // Союзники всегда получают право хода первыми.
        suite.startRound();
        enemies.forEach(enemy -> {
            enemy.beginRound();
            enemy.grantActionPoints(POINTS_PER_ROUND);
        });
        System.out.println("Round " + round + " begins: every able fighter gets "
                + POINTS_PER_ROUND + " action point");
        turn = Side.ALLIES;
    }

    // Три акта хода союзника. Каждый проверяет правила, выполняет действие
    // и списывает очко действия. Нарушение правила — исключение CombatException.

    // Базовая атака.
    public void attack(Fighter attacker, Fighter target) {
        performAction(attacker, () -> {
            requireAliveEnemy(target);
            attacker.attack(target);
        });
    }

    // Заклинание. Проверка маны происходит внутри castSpell до списания ресурсов.
    public void castSpell(Fighter caster, Fighter target) {
        performAction(caster, () -> {
            requireAliveEnemy(target);
            caster.castSpell(target);
        });
    }

    // Расходник из инвентаря свиты.
    public void useItem(String itemName, Fighter target) {
        performAction(target, () -> {
            BaseItem item = suite.getInventory().find(itemName);
            if (item == null) {
                throw new ItemNotFoundException(itemName, suite.getInventory().getName());
            }
            // Расходником может быть только предмет класса Consumable.
            if (!(item instanceof Consumable)) {
                throw new IllegalArgumentException("item '" + itemName + "' is not a consumable");
            }

            System.out.println("  fighter " + target.getId() + " uses '" + item.getName() + "' on himself");
            item.apply(target);

            // Из инвентаря изымается ровно один экземпляр: предмет израсходован.
            suite.getInventory().remove(item);
        });
    }

    /**
     * Ход переходит к противникам: каждый неповерженный противник с очком действия
     * атакует союзника с наименьшим здоровьем. Раунд завершён.
     */
    public void passTurn() {
        if (turn != Side.ALLIES) {
            throw new IllegalStateException("battle '" + name + "': it is not the allies' turn");
        }
        turn = Side.ENEMIES;
        System.out.println("Turn passes to the enemies");

        for (Fighter enemy : enemies) {
            // Противники действуют по тем же правилам: поверженный не ходит,
            // без очка действия не ходит.
            if (enemy.isDefeated() || enemy.getActionPoints() <= 0 || isOver()) {
                continue;
            }

            // Цель — союзник с наименьшим здоровьем среди неповерженных.
            List<Fighter> able = suite.getFighters().stream()
                    .filter(ally -> !ally.isDefeated())
                    .toList();
            if (able.isEmpty()) {
                break;
            }
            Fighter target = able.stream()
                    .min(Comparator.comparingInt(Fighter::getHealth))
                    .orElseThrow();

            enemy.attack(target);
            enemy.spendActionPoint();
        }

        turn = Side.NONE;
        System.out.println("Round " + round + " is over");
        printStatus();
    }

    // Бой окончен, когда все бойцы одной из сторон повержены.
    public boolean isOver() {
        return winner() != Side.NONE;
    }

    // Сторона-победитель; Side.NONE, пока бой идёт.
    public Side winner() {
        // Бой продолжается до полного уничтожения всех бойцов одной из сторон.
        boolean enemiesDefeated = enemies.stream().allMatch(Fighter::isDefeated);
        if (enemiesDefeated) {
            return Side.ALLIES;
        }
        if (suite.isDefeated()) {
            return Side.ENEMIES;
        }
        return Side.NONE;
    }

    public int getRound() {
        return round;
    }

    public Side getTurn() {
        return turn;
    }

    // Состояние всех участников боя.
    public void printStatus() {
        System.out.println("Status:");
        System.out.println("  [allies]");
        suite.getFighters().forEach(f -> System.out.println("  " + f.describe()));
        System.out.println("  [enemies]");
        enemies.forEach(f -> System.out.println("  " + f.describe()));
    }

    // Проверка перед действием союзника: идёт ход союзников, боец из свиты,
    // не повержен и имеет очко действия.
    private void requireAlliedAction(Fighter actor) {
        if (turn != Side.ALLIES) {
            throw new IllegalStateException("battle '" + name + "': it is not the allies' turn");
        }
        boolean ally = suite.getFighters().stream().anyMatch(f -> f == actor);
        if (!ally) {
            throw new IllegalArgumentException("fighter " + actor.getId() + " is not an ally");
        }
        // Правило 1: поверженный боец не действует.
        if (actor.isDefeated()) {
            throw new DefeatedFighterException(actor.getId());
        }
        // Правило 6: без очка действия действие отклоняется, ресурсы не меняются.
        if (actor.getActionPoints() <= 0) {
            throw new NoActionPointsException(actor.getId());
        }
    }

    // Шаблонный метод: скелет любого хода союзника один и тот же —
    // проверки правил, само действие, списание очка действия. Конкретные действия
    // (attack, castSpell, useItem) задают только шаг «что сделать».
    private void performAction(Fighter actor, Runnable action) {
        requireAlliedAction(actor);
        action.run();
        actor.spendActionPoint();
    }

    // Цель — живой противник. Обе проверки идут до действия, поэтому отказ ничего не меняет.
    private void requireAliveEnemy(Fighter target) {
        boolean enemy = enemies.stream().anyMatch(f -> f == target);
        if (!enemy) {
            throw new IllegalArgumentException("fighter " + target.getId() + " is not an enemy");
        }
        if (target.isDefeated()) {
            throw new DefeatedFighterException(target.getId());
        }
    }
}
