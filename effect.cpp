#include "effect.hpp"

namespace combat
{

Effect::Effect(std::string_view name, std::int32_t duration, std::int32_t attackModifier)
    : m_name(name)
    , m_duration(duration < 0 ? 0 : duration)
    , m_attackModifier(attackModifier)
{
}

std::string_view Effect::GetName() const
{
    return m_name;
}

std::int32_t Effect::GetDuration() const
{
    return m_duration;
}

std::int32_t Effect::GetAttackModifier() const
{
    return m_attackModifier;
}

void Effect::SetDuration(std::int32_t duration)
{
    // Правило: длительность эффекта не бывает отрицательной
    m_duration = duration < 0 ? 0 : duration;
}

bool Effect::operator==(const Effect& other) const
{
    return m_name == other.m_name && m_duration == other.m_duration
           && m_attackModifier == other.m_attackModifier;
}

std::string Effect::Describe() const
{
    std::string text = m_name + " (" + std::to_string(m_duration) + " rounds";
    if (m_attackModifier != 0)
    {
        text += ", attack " + std::to_string(m_attackModifier);
    }
    return text + ")";
}

} // namespace combat
