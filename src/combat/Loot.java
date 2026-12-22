package combat;

/**
 * Добыча с побеждённого противника: ровно один из трёх видов, у каждого свои данные.
 *
 * Аналог std::variant&lt;Gold, Experience, ItemDrop&gt; из C++. sealed перечисляет все допустимые
 * варианты, поэтому компилятор проверяет, что switch обработал каждый, — как std::visit.
 */
public sealed interface Loot permits Gold, Experience, ItemDrop {
    /** Описание добычи: switch по типу (Java 21), по варианту на каждый тип — как три лямбды в std::visit. */
    static String describe(Loot loot) {
        return switch (loot) {
            case Gold gold -> gold.describe();
            case Experience experience -> experience.points() + " XP";
            case ItemDrop item -> "item '" + item.name() + "'";
        };
    }
}
