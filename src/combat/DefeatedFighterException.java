package combat;

import java.io.Serial;

/** Правило 1: поверженный боец не совершает ходов и не может быть выбран целью. */
public class DefeatedFighterException extends CombatException {
    @Serial
    private static final long serialVersionUID = 1L;

    public DefeatedFighterException(int fighterId) {
        super("fighter " + fighterId + " is defeated");
    }
}
