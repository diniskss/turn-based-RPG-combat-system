#include "gold.hpp"

#include <algorithm>
#include <iostream>

namespace combat
{

Gold::Gold(std::int32_t amount)
    // Правило: сумма золота не бывает отрицательной.
    : m_amount(std::max<std::int32_t>(0, amount))
{
}

std::int32_t Gold::GetAmount() const
{
    return m_amount;
}

Gold& Gold::operator+=(Gold other)
{
    m_amount += other.m_amount;
    return *this;
}

Gold& Gold::operator*=(std::int32_t times)
{
    // Правило: количество не бывает отрицательным.
    m_amount *= std::max<std::int32_t>(0, times);
    return *this;
}

// Друг класса Gold: читает закрытое поле m_amount напрямую.
std::ostream& operator<<(std::ostream& out, const Gold& gold)
{
    return out << gold.m_amount << " gold";
}

} // namespace combat
