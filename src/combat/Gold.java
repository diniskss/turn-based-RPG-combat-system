package combat;

/**
 * Золото: денежная сумма в игре (цены, награды, кошелёк).
 *
 * В Java нет перегрузки операторов: знак + для объектов умеет складывать только строки.
 * Поэтому вместо операторов у суммы обычные методы: плюс() пишется как plus, умножение как times.
 *
 * record — класс-значение: конструктор, equals, hashCode и toString компилятор создаёт сам,
 * поэтому сравнение по содержимому и печать здесь писать не нужно.
 *
 * С ЛР 7 золото — ещё и один из вариантов добычи ({@link Loot}): запись реализует sealed-интерфейс.
 */
public record Gold(int amount) implements Comparable<Gold>, Loot {
    /** Компактный конструктор: правило — сумма золота не бывает отрицательной. */
    public Gold {
        amount = Math.max(0, amount);
    }

    /** Вместо оператора +: создаётся новая сумма, обе исходные не меняются. */
    public Gold plus(Gold other) {
        return new Gold(amount + other.amount);
    }

    /** Вместо оператора *: цена, умноженная на количество. */
    public Gold times(int count) {
        return new Gold(Math.max(0, count) * amount);
    }

    /** Вместо операторов сравнения: упорядочение по сумме (compareTo — из ЛР 5). */
    @Override
    public int compareTo(Gold other) {
        return Integer.compare(amount, other.amount);
    }

    /** Строку для печати собирает метод describe, а не оператор вывода. */
    public String describe() {
        return amount + " gold";
    }
}
