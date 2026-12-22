package combat;

import java.io.Serial;

/** Правило 6: за раунд боец не может потратить больше очков действия, чем ему начислено. */
public class NoActionPointsException extends CombatException {
    @Serial
    private static final long serialVersionUID = 1L;

    public NoActionPointsException(int fighterId) {
        super("fighter " + fighterId + " has no action points left");
    }
}
