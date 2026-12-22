package combat;

import java.io.Serial;

/** Предмет с таким названием в инвентаре не найден. */
public class ItemNotFoundException extends CombatException {
    @Serial
    private static final long serialVersionUID = 1L;

    public ItemNotFoundException(String itemName, String inventoryName) {
        super("item '" + itemName + "' is not found in inventory '" + inventoryName + "'");
    }
}
