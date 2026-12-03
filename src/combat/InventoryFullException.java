package combat;

/** Правило: в инвентаре не больше MAX_CAPACITY предметов. */
public class InventoryFullException extends CombatException {
    public InventoryFullException(String inventoryName) {
        super("inventory '" + inventoryName + "' is full");
    }
}
