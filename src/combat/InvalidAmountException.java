package combat;

/** Правило: величина (урон, лечение, бонус) должна быть положительной. */
public class InvalidAmountException extends CombatException {
    public InvalidAmountException(int amount) {
        super("invalid amount: " + amount + ", a positive number is expected");
    }
}
