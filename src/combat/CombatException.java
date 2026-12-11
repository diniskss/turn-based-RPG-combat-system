package combat;

import java.io.Serial;

/**
 * Базовое исключение предметной области: нарушение правил боя и инвентаря.
 * Наследник RuntimeException: непроверяемое исключение времени выполнения.
 */
public class CombatException extends RuntimeException {
    @Serial
    private static final long serialVersionUID = 1L;

    /** Сообщение об ошибке создаётся конкретным наследником. */
    protected CombatException(String message) {
        super(message);
    }
}
