#include "spell.hpp"
#include <iostream>
#include <stdexcept>

namespace combat
{

Spell::Spell(std::string_view name, std::int32_t manaCost, std::int32_t damage,
             std::shared_ptr<Effect> effect)
    : m_name(name)
    , m_manaCost(manaCost)
    , m_damage(damage)
    , m_effect(std::move(effect))
{
    // Проверки данных, а не правил боя: заклинание с нулевой ценой или без урона —
    // ошибка того, кто его создал.
    if (m_manaCost <= 0)
    {
        throw std::invalid_argument{ "spell '" + std::string(name) + "': mana cost must be positive" };
    }
    if (m_damage <= 0)
    {
        throw std::invalid_argument{ "spell '" + std::string(name) + "': damage must be positive" };
    }
}

Spell::~Spell() = default;

std::string_view Spell::GetName() const
{
    return m_name;
}

std::int32_t Spell::GetManaCost() const
{
    return m_manaCost;
}

std::int32_t Spell::GetDamage() const
{
    return m_damage;
}

bool Spell::HasEffect() const
{
    return m_effect != nullptr;
}

const Effect& Spell::GetEffect() const
{
    return *m_effect;
}

void Spell::Use() const
{
    std::cout << "  spell '" << m_name << "' is cast (cost " << m_manaCost << " mana, "
              << m_damage << " damage)\n";
}

} // namespace combat
