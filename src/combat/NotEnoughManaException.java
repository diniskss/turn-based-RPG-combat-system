package combat;

import java.io.Serial;

/** Правило 4: стоимость заклинания не может превышать текущий запас маны. */
public class NotEnoughManaException extends CombatException {
    @Serial
    private static final long serialVersionUID = 1L;

    public NotEnoughManaException(int required, int available) {
        super("not enough mana: required " + required + ", available " + available);
    }
}
