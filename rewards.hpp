#pragma once

#include <array>
#include <cstddef>
#include <span>

#include "gold.hpp"

namespace combat
{

// Ранг противника: три значения, всегда три.
enum class Rank
{
    eTraining,
    eRegular,
    eElite,
};

// Награда за победу по рангу противника: три значения, всегда три.
// std::array — набор, размер которого известен при компиляции и не меняется.
// Доступ по номеру в нём такой же быстрый, как в обычном массиве, но он знает свой размер.
inline const std::array<Gold, 3> REWARD_BY_RANK{ Gold{ 10 }, Gold{ 25 }, Gold{ 60 } };

// Награда за победу над противником ранга rank.
[[nodiscard]] inline Gold RewardFor(Rank rank)
{
    return REWARD_BY_RANK[static_cast<std::size_t>(rank)];
}

// Сумма сумм. Параметр — std::span: «окно» на чужие элементы Gold, лежащие подряд.
// Одна функция принимает и std::vector, и std::array, и их часть.
// Span ничего не копирует и ничем не владеет — это указатель на начало и длина;
// он не должен жить дольше контейнера, на который смотрит.
[[nodiscard]] Gold Total(std::span<const Gold> amounts);

} // namespace combat
