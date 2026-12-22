package combat;

import java.io.Serial;

/** Правило 3: в одном слоте экипировки стоит ровно один предмет. */
public class SlotOccupiedException extends CombatException {
    @Serial
    private static final long serialVersionUID = 1L;

    public SlotOccupiedException(int fighterId, String slot) {
        super("fighter " + fighterId + " already has a " + slot + " equipped");
    }
}
