package combat;

/**
 * Вычисления по правилам боя.
 *
 * В C++ аналог был свободной шаблонной функцией HitChance. В Java свободных функций нет,
 * поэтому метод статический: он вызывается по имени класса, без объекта.
 */
public final class CombatMath {
    private CombatMath() {
    }

    /**
     * Обобщённый метод с ограничением типа: T — любой наследник Number.
     * Правило игры: шанс попасть = атака / (атака + защита) * 100.
     * Компилятор выводит T из аргументов; int при вызове упаковывается в Integer.
     */
    public static <T extends Number> double hitChance(T attack, T defense) {
        double a = attack.doubleValue();
        double d = defense.doubleValue();
        if (a + d == 0) {
            throw new IllegalArgumentException("HitChance: attack + defense == 0");
        }
        return 100.0 * a / (a + d);
    }
}
