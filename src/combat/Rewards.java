package combat;

import java.util.List;

/**
 * Награды за победу.
 * В C++ аналоги были таблицей в std::array и функцией Total(std::span&lt;const Gold&gt;).
 */
public final class Rewards {
    /** Ранг противника: три значения, всегда три. */
    public enum Rank {
        /** Тренировочный. */
        TRAINING,
        /** Обычный. */
        REGULAR,
        /** Элитный. */
        ELITE
    }

    /** Награда за победу по рангу противника: три значения, всегда три. Размер массива не меняется. */
    public static final Gold[] BY_RANK = { new Gold(10), new Gold(25), new Gold(60) };

    private Rewards() {
    }

    /** Награда за победу над противником ранга rank: доступ по номеру в массиве быстрый. */
    public static Gold forRank(Rank rank) {
        return BY_RANK[rank.ordinal()];
    }

    /**
     * Сумма сумм. Прямого аналога std::span в Java нет: метод принимает List,
     * а «окном» на часть списка служит List.subList(from, to), на массив — Arrays.asList.
     */
    public static Gold total(List<Gold> amounts) {
        // reduce — аналог std::accumulate: к начальной сумме прибавляется каждый элемент.
        return amounts.stream().reduce(new Gold(0), Gold::plus);
    }
}
