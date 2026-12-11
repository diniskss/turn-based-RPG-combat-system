package combat;

/** Правило: стоимость заклинания не может превышать текущий запас маны. */
public class NotEnoughManaException extends CombatException {
    public NotEnoughManaException(int required, int available) {
        super("not enough mana: required " + required + ", available " + available);
    }
}
