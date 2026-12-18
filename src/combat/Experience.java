package combat;

/** Опыт: награда за победу в очках опыта. Один из вариантов добычи ({@link Loot}). */
public record Experience(int points) implements Loot {
}
