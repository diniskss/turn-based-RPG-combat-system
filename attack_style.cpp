#include "attack_style.hpp"

#include "fighter.hpp"

namespace combat
{

std::int32_t NormalAttack::Damage(const Fighter& attacker) const
{
    // Обычный удар: урон равен атаке бойца.
    return attacker.GetAttack();
}

std::string_view NormalAttack::Name() const
{
    return "normal";
}

std::int32_t CriticalAttack::Damage(const Fighter& attacker) const
{
    // Критический удар: двойной урон.
    return attacker.GetAttack() * 2;
}

std::string_view CriticalAttack::Name() const
{
    return "critical";
}

} // namespace combat
