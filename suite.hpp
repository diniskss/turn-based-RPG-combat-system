#pragma once

#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "fighter.hpp"
#include "inventory.hpp"

namespace combat
{

// Свита: отряд союзных бойцов, подконтрольных игроку.
// Состоит из бойцов (агрегация: бойцы существуют сами по себе)
// и владеет одним инвентарём (композиция: без свиты общий инвентарь не имеет смысла).
class Suite
{
private:
    std::string m_name;

    // Агрегация: свита хранит на бойцов слабые ссылки, роспуск свиты бойцов не уничтожает.
    std::vector<std::weak_ptr<Fighter>> m_fighters;

    // Композиция: инвентарь принадлежит одной свите.
    Inventory m_inventory;

public:
    explicit Suite(std::string_view name);

    Suite() = delete;
    Suite(const Suite&) = delete;
    Suite(Suite&&) = delete;
    Suite& operator=(const Suite&) = delete;
    Suite& operator=(Suite&&) = delete;

    ~Suite() = default;

    [[nodiscard]] std::string_view GetName() const;

    // Добавление внешнего бойца (агрегация).
    void AddFighter(const std::shared_ptr<Fighter>& fighter);

    // Бойцы свиты, которые ещё существуют (в порядке добавления).
    [[nodiscard]] std::vector<std::shared_ptr<Fighter>> GetFighters() const;

    // Инвентарь свиты.
    [[nodiscard]] Inventory& GetInventory();

    // Начало раунда: каждый неповерженный боец получает очко действия.
    void StartRound();

    // Свита повержена, если повержены все её бойцы.
    [[nodiscard]] bool IsDefeated() const;

    // Содержательный метод: проверка состояния отряда.
    void InspectSuite() const;
};

} // namespace combat
