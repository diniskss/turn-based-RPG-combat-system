package combat;

import java.io.Serial;

/** Правило: в инвентаре не больше Inventory.MAX_CAPACITY предметов. */
public class InventoryFullException extends CombatException {
    @Serial
    private static final long serialVersionUID = 1L;

    public InventoryFullException(String inventoryName) {
        super("inventory '" + inventoryName + "' is full");
    }
}
