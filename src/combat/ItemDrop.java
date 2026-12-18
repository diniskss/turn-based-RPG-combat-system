package combat;

/** Предмет, выпавший с побеждённого противника. Один из вариантов добычи ({@link Loot}). */
public record ItemDrop(String name) implements Loot {
}
