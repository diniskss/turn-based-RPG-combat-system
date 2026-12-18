#include "reward_rule.hpp"
#include <stdexcept>

#include "fighter.hpp"

namespace combat
{

RewardCalculator::RewardCalculator(std::function<Gold(const Fighter&)> rule)
    : m_rule(std::move(rule))
{
    if (!m_rule)
    {
        // Пустое правило — ошибка программирования, как пустой стиль атаки у бойца.
        throw std::invalid_argument("reward rule must not be empty");
    }
}

void RewardCalculator::SetRule(std::function<Gold(const Fighter&)> rule)
{
    if (!rule)
    {
        throw std::invalid_argument("reward rule must not be empty");
    }
    m_rule = std::move(rule);
}

Gold RewardCalculator::RewardFor(const Fighter& defeated) const
{
    // Вызов хранимой функции: какая лямбда внутри — класс не знает.
    return m_rule(defeated);
}

} // namespace combat
