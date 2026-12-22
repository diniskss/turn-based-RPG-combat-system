package combat;

/**
 * Заклинание: активный навык бойца, расходующий ману.
 * Применяется бойцом к другому бойцу: наносит урон и может наложить эффект.
 */
public class Spell {
    private final String name;
    private final int manaCost;
    private final int damage;

    // Эффект необязателен: null — заклинание наносит только урон.
    private final Effect effect;

    public Spell(String name, int manaCost, int damage, Effect effect) {
        // Проверки данных, а не правил боя: заклинание с нулевой ценой или без урона —
        // ошибка того, кто его создал.
        if (manaCost <= 0) {
            throw new IllegalArgumentException("spell '" + name + "': mana cost must be positive");
        }
        if (damage <= 0) {
            throw new IllegalArgumentException("spell '" + name + "': damage must be positive");
        }
        this.name = name;
        this.manaCost = manaCost;
        this.damage = damage;
        this.effect = effect;
    }

    public String getName() {
        return name;
    }

    public int getManaCost() {
        return manaCost;
    }

    public int getDamage() {
        return damage;
    }

    // Есть ли у заклинания эффект.
    public boolean hasEffect() {
        return effect != null;
    }

    public Effect getEffect() {
        return effect;
    }

    /** Сообщает о применении заклинания. */
    public void use() {
        System.out.println("  spell '" + name + "' is cast (cost " + manaCost + " mana, " + damage + " damage)");
    }
}
