#include "fighter.hpp"

#include <algorithm>
#include <iostream>
#include <numeric>
#include <ranges>
#include <stdexcept>

#include "armor.hpp"
#include "attack_style.hpp"
#include "base_item.hpp"
#include "errors.hpp"
#include "i_equipable.hpp"
#include "weapon.hpp"

namespace combat
{

Fighter::Fighter(std::int32_t id, std::int32_t health, std::int32_t mana,
                 std::int32_t attack, std::int32_t defense,
                 std::string_view spellName, std::int32_t spellCost, std::int32_t spellDamage,
                 std::shared_ptr<Effect> spellEffect)
    : m_id(id)
    , m_health(health)
    , m_maxHealth(health)
    , m_mana(mana)
    , m_maxMana(mana)
    , m_actionPoints(0)                  // очки действия начисляются в начале раунда
    , m_attack(attack)
    , m_defense(defense)
    , m_spell(spellName, spellCost, spellDamage, std::move(spellEffect))   // Spell создаётся здесь, ДО тела конструктора
    // Статическое конфигурирование по умолчанию: обычная атака.
    // Подставить другой стиль можно и позже, методом SetAttackStyle.
    , m_attackStyle(std::make_unique<NormalAttack>())
{
    // Проверки данных бойца: боец с нулевым здоровьем не может вступить в бой.
    if (m_health <= 0 || m_mana < 0 || m_attack < 0 || m_defense < 0)
    {
        throw std::invalid_argument{ "fighter " + std::to_string(m_id) + ": invalid characteristics" };
    }
}

void Fighter::SetAttackStyle(std::unique_ptr<IAttackStyle> style)
{
    if (!style)
    {
        // Пустой стиль — ошибка программирования, а не правил предметной области.
        throw std::invalid_argument("attack style must not be empty");
    }
    std::cout << "  fighter " << m_id << " changes attack style: '" << m_attackStyle->Name()
              << "' -> '" << style->Name() << "'\n";
    m_attackStyle = std::move(style);
}

std::int32_t Fighter::GetId() const { return m_id; }
std::int32_t Fighter::GetHealth() const { return m_health; }
std::int32_t Fighter::GetMaxHealth() const { return m_maxHealth; }
std::int32_t Fighter::GetMana() const { return m_mana; }
std::int32_t Fighter::GetMaxMana() const { return m_maxMana; }
std::int32_t Fighter::GetActionPoints() const { return m_actionPoints; }
std::int32_t Fighter::GetDefense() const { return m_defense; }
const Spell& Fighter::GetSpell() const { return m_spell; }
const std::vector<Effect>& Fighter::GetEffects() const { return m_effects; }

std::int32_t Fighter::GetAttack() const
{
    // Базовая атака плюс модификаторы всех наложенных эффектов.
    const auto modifier = std::accumulate(m_effects.begin(), m_effects.end(), std::int32_t{ 0 },
                                          [](std::int32_t sum, const Effect& effect)
                                          { return sum + effect.GetAttackModifier(); });
    return std::max(0, m_attack + modifier);
}

bool Fighter::IsDefeated() const
{
    return m_health <= 0;
}

void Fighter::BeginRound()
{
    // Длительность каждого эффекта уменьшается на один раунд.
    std::ranges::for_each(m_effects, [](Effect& effect) { effect.SetDuration(effect.GetDuration() - 1); });

    // Закончившиеся эффекты снимаются: remove_if сдвигает оставшиеся в начало, erase удаляет хвост.
    const auto expired = std::ranges::remove_if(m_effects, [](const Effect& effect)
                                                { return effect.GetDuration() == 0; });
    std::ranges::for_each(expired, [this](const Effect& effect)
                          { std::cout << "  effect '" << effect.GetName() << "' on fighter " << m_id
                                      << " has expired\n"; });
    m_effects.erase(expired.begin(), expired.end());
}

bool Fighter::GrantActionPoints(std::int32_t amount)
{
    if (amount <= 0)
    {
        throw InvalidAmountError{ amount };
    }
    // Правило 1: поверженный боец не получает очков действия.
    if (IsDefeated())
    {
        return false;
    }
    m_actionPoints += amount;
    return true;
}

void Fighter::SpendActionPoint()
{
    // Правило 6: потратить можно только начисленное.
    if (m_actionPoints <= 0)
    {
        throw NoActionPointsError{ m_id };
    }
    --m_actionPoints;
}

void Fighter::Attack(Fighter& target)
{
    // Боец не решает сам, сколько урона наносить, — поручает это объекту поведения.
    const auto rawDamage = m_attackStyle->Damage(*this);

    // Защита цели уменьшает урон, но любой удар снимает хотя бы 1 здоровье.
    const auto damage = std::max(1, rawDamage - target.GetDefense());

    std::cout << "  fighter " << m_id << " attacks fighter " << target.GetId()
              << " with '" << m_attackStyle->Name() << "' style: " << rawDamage << " - "
              << target.GetDefense() << " defense = " << damage << " damage\n";
    target.TakeDamage(damage);
}

void Fighter::TakeDamage(std::int32_t amount)
{
    // Правило: величина урона должна быть положительной.
    if (amount <= 0)
    {
        throw InvalidAmountError{ amount };
    }

    const auto oldHealth = m_health;
    m_health -= amount;

    // Правило 2: здоровье не может быть меньше 0
    if (m_health < 0)
    {
        m_health = 0;
    }
    std::cout << "  fighter " << m_id << " takes " << amount
              << " damage: HP " << oldHealth << " -> " << m_health << '\n';

    // Правило 1: поверженный боец теряет право действовать.
    if (IsDefeated())
    {
        m_actionPoints = 0;
        std::cout << "  fighter " << m_id << " is defeated and loses all action points\n";
    }
}

void Fighter::CastSpell(Fighter& target)
{
    // Порядок важен: сначала все проверки, и только потом расход ресурсов.
    if (IsDefeated())
    {
        throw DefeatedFighterError{ m_id };
    }
    if (target.IsDefeated())
    {
        throw DefeatedFighterError{ target.GetId() };
    }

    // Правило 4: стоимость заклинания не может превышать текущий запас маны.
    // Мана не списывается, пока заклинание не применено.
    if (m_mana < m_spell.GetManaCost())
    {
        throw NotEnoughManaError{ m_spell.GetManaCost(), m_mana };
    }

    const auto oldMana = m_mana;
    m_mana -= m_spell.GetManaCost();
    std::cout << "  fighter " << m_id << " casts '" << m_spell.GetName() << "' on fighter "
              << target.GetId() << ": mana " << oldMana << " -> " << m_mana << '\n';
    m_spell.Use();

    // Урон заклинания: той же операцией TakeDamage, что и базовая атака.
    target.TakeDamage(m_spell.GetDamage());

    // Связь Spell -> Effect необязательна: если эффекта нет, он и не накладывается.
    if (m_spell.HasEffect())
    {
        target.ApplyEffect(m_spell.GetEffect());
    }
}

void Fighter::ApplyEffect(const Effect& effect)
{
    // Эффект без длительности не накладывается.
    if (effect.GetDuration() <= 0)
    {
        return;
    }
    m_effects.push_back(effect);
    std::cout << "  effect '" << effect.GetName() << "' is applied to fighter " << m_id
              << " for " << effect.GetDuration() << " rounds\n";
}

void Fighter::RestoreHealth(std::int32_t amount)
{
    // Правило: количество не бывает отрицательным, иначе «лечение» наносило бы урон.
    if (amount < 0)
    {
        throw InvalidAmountError{ amount };
    }

    const auto oldHealth = m_health;
    m_health += amount;

    // Правило 2: здоровье не может быть больше максимального
    if (m_health > m_maxHealth)
    {
        m_health = m_maxHealth;
    }
    std::cout << "  fighter " << m_id << " restores " << amount
              << " health: HP " << oldHealth << " -> " << m_health << '\n';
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

    // Правило 2: мана не может быть больше максимальной
    if (m_mana > m_maxMana)
    {
        m_mana = m_maxMana;
    }
    std::cout << "  fighter " << m_id << " restores " << amount
              << " mana: mana " << oldMana << " -> " << m_mana << '\n';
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
    std::cout << "  fighter " << m_id << ": attack " << oldAttack << " -> " << GetAttack() << '\n';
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
    std::cout << "  fighter " << m_id << ": defense " << oldDefense << " -> " << m_defense << '\n';
}

void Fighter::Equip(const BaseItem& item)
{
    // Контракт «предмет можно надеть»: расходник надеть нельзя.
    const auto* equipable = dynamic_cast<const IEquipable*>(&item);
    if (equipable == nullptr)
    {
        throw std::invalid_argument{ "item '" + std::string(item.GetName()) + "' cannot be equipped" };
    }

    // Слот зависит от вида предмета: оружие или броня.
    const auto isWeapon = dynamic_cast<const Weapon*>(&item) != nullptr;
    auto& slot = isWeapon ? m_weapon : m_armor;

    // Правило 3: в одном слоте ровно один предмет.
    if (slot != nullptr)
    {
        throw SlotOccupiedError{ m_id, isWeapon ? "weapon" : "armor" };
    }

    // Сначала бонус (может отклонить предмет с неверным бонусом), потом запись в слот.
    equipable->Equip(*this);
    slot = &item;
    std::cout << "  fighter " << m_id << " equips '" << item.GetName() << "'\n";
}

std::string Fighter::Describe() const
{
    std::string text = "Fighter " + std::to_string(m_id)
                       + ": HP " + std::to_string(m_health) + "/" + std::to_string(m_maxHealth)
                       + ", mana " + std::to_string(m_mana) + "/" + std::to_string(m_maxMana)
                       + ", AP " + std::to_string(m_actionPoints)
                       + ", attack " + std::to_string(GetAttack()) + " (base " + std::to_string(m_attack) + ")"
                       + ", defense " + std::to_string(m_defense);
    if (!m_effects.empty())
    {
        // Описания эффектов собираются через запятую.
        text += ", effects: ";
        bool first = true;
        std::ranges::for_each(m_effects, [&text, &first](const Effect& effect)
                              {
                                  if (!first)
                                  {
                                      text += ", ";
                                  }
                                  first = false;
                                  text += effect.Describe();
                              });
    }
    if (IsDefeated())
    {
        text += " [defeated]";
    }
    return text;
}

} // namespace combat
