package combat;

import java.io.Serial;

/** Правило: величина (урон, лечение, бонус) должна быть положительной. */
public class InvalidAmountException extends CombatException {
    @Serial
    private static final long serialVersionUID = 1L;

    public InvalidAmountException(int amount) {
        super("invalid amount: " + amount + ", a positive number is expected");
    }
}
