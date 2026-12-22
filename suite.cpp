#include "suite.hpp"
#include <algorithm>
#include <iostream>
#include <iterator>
#include <ranges>
#include <stdexcept>

namespace combat
{

Suite::Suite(std::string_view name)
    : m_name(name)
    // Композиция: инвентарь создаётся вместе со свитой в списке инициализации.
    , m_inventory("Stash of " + std::string(name))
{
}

std::string_view Suite::GetName() const
{
    return m_name;
}

void Suite::AddFighter(const std::shared_ptr<Fighter>& fighter)
{
    if (!fighter)
    {
        throw std::invalid_argument{ "cannot add an empty fighter to '" + m_name + "'" };
    }
    m_fighters.push_back(fighter); // shared_ptr -> weak_ptr неявно
}

std::vector<std::shared_ptr<Fighter>> Suite::GetFighters() const
{
    std::vector<std::shared_ptr<Fighter>> fighters;
    // lock() даёт shared_ptr или пустой указатель, если боец уже уничтожен.
    // Представление отбирает только живых бойцов, копия складывает их в вектор.
    auto alive = m_fighters
        | std::views::transform([](const auto& weak) { return weak.lock(); })
        | std::views::filter([](const auto& fighter) { return fighter != nullptr; });
    std::ranges::copy(alive, std::back_inserter(fighters));
    return fighters;
}

Inventory& Suite::GetInventory()
{
    return m_inventory;
}

void Suite::StartRound()
{
    const auto fighters = GetFighters();
    // Каждому бойцу свиты: снять закончившиеся эффекты и начислить очко действия.
    std::ranges::for_each(fighters, [](const auto& fighter) { fighter->BeginRound(); });
    std::ranges::for_each(fighters, [](const auto& fighter) { fighter->GrantActionPoints(1); });
}

bool Suite::IsDefeated() const
{
    const auto fighters = GetFighters();
    // Свита без бойцов тоже не может продолжать бой.
    return std::ranges::all_of(fighters, [](const auto& fighter) { return fighter->IsDefeated(); });
}

void Suite::InspectSuite() const
{
    const auto fighters = GetFighters();
    std::cout << "Suite '" << m_name << "': " << fighters.size() << " fighter(s)\n";
    std::ranges::for_each(fighters, [](const auto& fighter)
                          { std::cout << "  " << fighter->Describe() << '\n'; });
}

} // namespace combat
