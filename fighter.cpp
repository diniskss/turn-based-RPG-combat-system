#include "fighter.hpp"

#include <iostream>
#include <stdexcept>

#include "attack_style.hpp"
#include "errors.hpp"

namespace combat
{

Fighter::Fighter(std::int32_t id, std::int32_t health, std::int32_t mana, std::int32_t actionPoints,
                 std::string_view spellName, std::int32_t spellCost,
                 std::int32_t attack, std::int32_t defense)
    : m_id(id)
    , m_health(health)
    , m_maxHealth(health)
    , m_mana(mana)
    , m_maxMana(mana)
    , m_actionPoints(actionPoints)
    , m_attack(attack)
    , m_defense(defense)
    , m_spell(spellName, spellCost)   // Spell создаётся здесь, ДО тела конструктора
    // Статическое конфигурирование по умолчанию: обычная атака.
    // Подставить другой стиль можно и позже, методом SetAttackStyle.
    , m_attackStyle(std::make_unique<NormalAttack>())
{
    std::cout << "[Fighter] Created fighter ID: " << m_id << "\n";
}

Fighter::~Fighter() noexcept
{
    // m_spell и m_attackStyle уничтожатся автоматически ПОСЛЕ выполнения этого тела
    std::cout << "[Fighter] Destroyed fighter ID: " << m_id << "\n";
}

void Fighter::SetAttackStyle(std::unique_ptr<IAttackStyle> style)
{
    if (!style)
    {
        // Пустой стиль — ошибка программирования, а не правил предметной области:
        // нарушение, которого в правильной программе быть не должно (std::logic_error).
        throw std::invalid_argument("attack style must not be empty");
    }
    std::cout << "[Fighter] ID: " << m_id << " attack style: '" << m_attackStyle->Name()
              << "' -> '" << style->Name() << "'\n";
    m_attackStyle = std::move(style);
}

std::string_view Fighter::AttackStyleName() const
{
    return m_attackStyle->Name();
}

void Fighter::Attack(Fighter& target)
{
    // Боец не решает сам, сколько урона наносить, — поручает это объекту поведения.
    const auto damage = m_attackStyle->Damage(*this);
    std::cout << "[Fighter] ID: " << m_id << " attacks fighter " << target.GetId()
              << " with '" << m_attackStyle->Name() << "' style: " << damage << " damage\n";
    target.TakeDamage(damage);
}

std::int32_t Fighter::GetId() const { return m_id; }
std::int32_t Fighter::GetHealth() const { return m_health; }
std::int32_t Fighter::GetMana() const { return m_mana; }
std::int32_t Fighter::GetActionPoints() const { return m_actionPoints; }
std::int32_t Fighter::GetAttack() const { return m_attack; }
std::int32_t Fighter::GetDefense() const { return m_defense; }
const Spell& Fighter::GetSpell() const { return m_spell; }

void Fighter::TakeDamage(std::int32_t amount)
{
    // Правило: величина урона должна быть положительной.
    if (amount <= 0)
    {
        throw InvalidAmountError{ amount };
    }

    const auto oldHealth = m_health;
    m_health -= amount;

    // Правило: здоровье не может быть меньше 0
    if (m_health < 0)
    {
        m_health = 0;
    }
    std::cout << "[Fighter] ID: " << m_id << " took " << amount
              << " damage. HP: " << oldHealth << " -> " << m_health << "\n";
}

void Fighter::RestoreHealth(std::int32_t amount)
{
    // Правило: количество не бывает отрицательным, иначе «лечение» наносило бы урон.
    // Раньше действие молча отклонялось, теперь создаётся исключение.
    if (amount < 0)
    {
        throw InvalidAmountError{ amount };
    }

    const auto oldHealth = m_health;
    m_health += amount;

    // Правило: здоровье не может быть больше максимального
    if (m_health > m_maxHealth)
    {
        m_health = m_maxHealth;
    }
    std::cout << "[Fighter] ID: " << m_id << " restored " << amount
              << " health. HP: " << oldHealth << " -> " << m_health << "\n";
}

void Fighter::RestoreMana(std::int32_t amount)
{
    // Правило: количество не бывает отрицательным.
    if (amount < 0)
    {
        throw InvalidAmountError{ amount };
    }

    const auto oldMana = m_mana;
    m_mana += amount;

    // Правило: мана не может быть больше максимальной
    if (m_mana > m_maxMana)
    {
        m_mana = m_maxMana;
    }
    std::cout << "[Fighter] ID: " << m_id << " restored " << amount
              << " mana. Mana: " << oldMana << " -> " << m_mana << "\n";
}

void Fighter::IncreaseAttack(std::int32_t bonus)
{
    // Правило: оружие повышает атаку, а не снижает.
    if (bonus <= 0)
    {
        throw InvalidAmountError{ bonus };
    }

    const auto oldAttack = m_attack;
    m_attack += bonus;
    std::cout << "[Fighter] ID: " << m_id << " attack: " << oldAttack << " -> " << m_attack << "\n";
}

void Fighter::IncreaseDefense(std::int32_t bonus)
{
    // Правило: броня повышает защиту, а не снижает.
    if (bonus <= 0)
    {
        throw InvalidAmountError{ bonus };
    }

    const auto oldDefense = m_defense;
    m_defense += bonus;
    std::cout << "[Fighter] ID: " << m_id << " defense: " << oldDefense << " -> " << m_defense << "\n";
}

void Fighter::CastSpell()
{
    const auto cost = m_spell.GetManaCost();

    // Правило: стоимость заклинания не может превышать текущий запас маны.
    // Раньше метод возвращал false, теперь сообщает об ошибке исключением.
    if (m_mana < cost)
    {
        throw NotEnoughManaError{ cost, m_mana };
    }

    m_mana -= cost;
    m_spell.Use();
    std::cout << "[Fighter] ID: " << m_id << " successfully cast spell. Remaining mana: " << m_mana << "\n";
}

} // namespace combat