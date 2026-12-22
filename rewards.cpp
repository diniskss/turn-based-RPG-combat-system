#include "rewards.hpp"
#include <numeric>

namespace combat
{

Gold Total(std::span<const Gold> amounts)
{
    // Суммирование делает алгоритм std::accumulate: к начальной сумме 0 gold
    // прибавляется каждый элемент диапазона.
    return std::accumulate(amounts.begin(), amounts.end(), Gold{ 0 },
                           [](const Gold& sum, const Gold& amount) { return sum + amount; });
}

} // namespace combat
