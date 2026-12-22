#include "battle.hpp"
#include <algorithm>
#include <functional>
#include <iostream>
#include <ranges>
#include <stdexcept>

#include "consumable.hpp"
#include "errors.hpp"

namespace combat
{

Battle::Battle(std::string_view name, Suite& suite, std::vector<std::shared_ptr<Fighter>> enemies)
    : m_name(name)
    , m_suite(suite)
    , m_enemies(std::move(enemies))
{
    // Отряд противников состоит не менее чем из одного бойца — это данные боя, а не правило.
    if (m_enemies.empty())
    {
        throw std::invalid_argument{ "battle '" + std::string(name) + "': no enemies" };
    }
    std::cout << "Battle '" << m_name << "': suite '" << suite.GetName() << "' against "
              << m_enemies.size() << " enemy fighter(s)\n";
}

void Battle::StartRound()
{
    if (IsOver())
    {
        throw std::logic_error{ "battle '" + m_name + "' is over" };
    }

    ++m_round;
    std::cout << "\n--- Round " << m_round << " ---\n";

    // Союзники всегда получают право хода первыми.
    m_suite.StartRound();
    std::ranges::for_each(m_enemies, [](const auto& enemy)
                          {
                              enemy->BeginRound();
                              enemy->GrantActionPoints(POINTS_PER_ROUND);
                          });
    std::cout << "Round " << m_round << " begins: every able fighter gets "
              << POINTS_PER_ROUND << " action point\n";
    m_turn = Side::Allies;
}

// Шаблонный метод: скелет любого хода союзника один и тот же —
// проверки правил, само действие, списание очка действия. Конкретные действия
// (Attack, CastSpell, UseItem) задают только шаг «что сделать».
void Battle::PerformAction(Fighter& actor, const std::function<void()>& action)
{
    RequireAlliedAction(actor);
    action();
    actor.SpendActionPoint();
}

void Battle::Attack(Fighter& attacker, Fighter& target)
{
    PerformAction(attacker, [&]
    {
        RequireAliveEnemy(target);
        attacker.Attack(target);
    });
}

void Battle::CastSpell(Fighter& caster, Fighter& target)
{
    // Проверка маны происходит внутри CastSpell до списания ресурсов.
    PerformAction(caster, [&]
    {
        RequireAliveEnemy(target);
        caster.CastSpell(target);
    });
}

void Battle::UseItem(std::string_view itemName, Fighter& target)
{
    PerformAction(target, [&]
    {
        const auto* item = m_suite.GetInventory().Find(itemName);
        if (item == nullptr)
        {
            throw ItemNotFoundError{ itemName, m_suite.GetInventory().GetName() };
        }
        // Расходником может быть только предмет класса Consumable.
        if (dynamic_cast<const Consumable*>(item) == nullptr)
        {
            throw std::invalid_argument{ "item '" + std::string(itemName) + "' is not a consumable" };
        }

        std::cout << "  fighter " << target.GetId() << " uses '" << item->GetName() << "' on himself\n";
        item->Apply(target);

        // Из инвентаря изымается ровно один экземпляр: предмет израсходован.
        m_suite.GetInventory().Remove(*item);
    });
}

void Battle::PassTurn()
{
    if (m_turn != Side::Allies)
    {
        throw std::logic_error{ "battle '" + m_name + "': it is not the allies' turn" };
    }
    m_turn = Side::Enemies;
    std::cout << "Turn passes to the enemies\n";

    for (const auto& enemy : m_enemies)
    {
        // Противники действуют по тем же правилам: поверженный не ходит,
        // без очка действия не ходит.
        if (enemy->IsDefeated() || enemy->GetActionPoints() <= 0 || IsOver())
        {
            continue;
        }

        // Цель — союзник с наименьшим здоровьем среди неповерженных.
        const auto able = m_suite.GetFighters();
        auto allies = able | std::views::filter([](const auto& ally) { return !ally->IsDefeated(); });
        const auto target = std::ranges::min_element(allies, {},
                                                     [](const auto& ally) { return ally->GetHealth(); });
        if (target == allies.end())
        {
            break;
        }

        enemy->Attack(**target);
        enemy->SpendActionPoint();
    }

    m_turn = Side::None;
    std::cout << "Round " << m_round << " is over\n";
    PrintStatus();
}

bool Battle::IsOver() const
{
    return Winner() != Side::None;
}

Side Battle::Winner() const
{
    // Бой продолжается до полного уничтожения всех бойцов одной из сторон.
    const auto enemiesDefeated = std::ranges::all_of(m_enemies, [](const auto& enemy)
                                                     { return enemy->IsDefeated(); });
    if (enemiesDefeated)
    {
        return Side::Allies;
    }
    if (m_suite.IsDefeated())
    {
        return Side::Enemies;
    }
    return Side::None;
}

std::int32_t Battle::GetRound() const
{
    return m_round;
}

Side Battle::GetTurn() const
{
    return m_turn;
}

void Battle::PrintStatus() const
{
    const auto describe = [](const auto& fighter) { std::cout << "  " << fighter->Describe() << '\n'; };
    std::cout << "Status:\n  [allies]\n";
    std::ranges::for_each(m_suite.GetFighters(), describe);
    std::cout << "  [enemies]\n";
    std::ranges::for_each(m_enemies, describe);
}

void Battle::RequireAlliedAction(Fighter& actor)
{
    // Действие выполняет только боеспособный союзник в свой ход.
    if (m_turn != Side::Allies)
    {
        throw std::logic_error{ "battle '" + m_name + "': it is not the allies' turn" };
    }
    if (!IsAlly(actor))
    {
        throw std::invalid_argument{ "fighter " + std::to_string(actor.GetId()) + " is not an ally" };
    }
    // Правило 1: поверженный боец не действует.
    if (actor.IsDefeated())
    {
        throw DefeatedFighterError{ actor.GetId() };
    }
    // Правило 6: без очка действия действие отклоняется, ресурсы не меняются.
    if (actor.GetActionPoints() <= 0)
    {
        throw NoActionPointsError{ actor.GetId() };
    }
}

bool Battle::IsAlly(const Fighter& fighter) const
{
    const auto allies = m_suite.GetFighters();
    return std::ranges::any_of(allies, [&fighter](const auto& ally) { return ally.get() == &fighter; });
}

bool Battle::IsEnemy(const Fighter& fighter) const
{
    return std::ranges::any_of(m_enemies, [&fighter](const auto& enemy) { return enemy.get() == &fighter; });
}

// Цель — живой противник. Обе проверки идут до действия, поэтому отказ ничего не меняет.
void Battle::RequireAliveEnemy(Fighter& target) const
{
    if (!IsEnemy(target))
    {
        throw std::invalid_argument{ "fighter " + std::to_string(target.GetId()) + " is not an enemy" };
    }
    if (target.IsDefeated())
    {
        throw DefeatedFighterError{ target.GetId() };
    }
}

} // namespace combat
