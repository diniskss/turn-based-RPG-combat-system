#pragma once

#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "suite.hpp"

namespace combat
{

// Сторона боя.
enum class Side
{
    None,     // бой не идёт или раунд закончен
    Allies,   // ходит свита
    Enemies   // ходят противники
};

// Бой: пошаговое сражение свиты с отрядом противников.
// Ведёт бой по раундам: начисляет очки действия, выполняет действия сторон,
// передаёт ход и выявляет сторону-победителя.
//
// Правило очереди: в начале раунда право хода получают союзники.
// Ход бойца — одно действие (базовая атака, заклинание или расходник),
// за каждое выполненное действие списывается очко действия.
class Battle
{
public:
    // Сколько очков действия боец получает за раунд.
    static constexpr std::int32_t POINTS_PER_ROUND = 1;

private:
    std::string m_name;
    std::int32_t m_round = 0;
    Side m_turn = Side::None;

    // Бой идёт между одной свитой и отрядом противников;
    // свита и бойцы живут и между боями, поэтому хранятся ссылки.
    Suite& m_suite;
    std::vector<std::shared_ptr<Fighter>> m_enemies;

public:
    explicit Battle(std::string_view name, Suite& suite, std::vector<std::shared_ptr<Fighter>> enemies);

    Battle() = delete;
    Battle(const Battle&) = delete;
    Battle(Battle&&) = delete;
    Battle& operator=(const Battle&) = delete;
    Battle& operator=(Battle&&) = delete;

    ~Battle() = default;

    // Начало раунда: номер раунда растёт, обе стороны получают очки действия,
    // ход переходит к союзникам.
    void StartRound();

    // Три акта хода союзника. Каждый задаёт только само действие; проверки правил
    // и списание очка действия выполняет общий шаблонный метод PerformAction.
    // Нарушение правила — исключение CombatError.
    void Attack(Fighter& attacker, Fighter& target);
    void CastSpell(Fighter& caster, Fighter& target);
    void UseItem(std::string_view itemName, Fighter& target);

    // Ход переходит к противникам: каждый неповерженный противник с очком действия
    // атакует союзника с наименьшим здоровьем. Раунд завершён.
    void PassTurn();

    // Бой окончен, когда все бойцы одной из сторон повержены.
    [[nodiscard]] bool IsOver() const;

    // Сторона-победитель; Side::None, пока бой идёт.
    [[nodiscard]] Side Winner() const;

    [[nodiscard]] std::int32_t GetRound() const;
    [[nodiscard]] Side GetTurn() const;

    // Состояние всех участников боя.
    void PrintStatus() const;

private:
    // Шаблонный метод: скелет любого хода союзника — проверки правил,
    // действие, списание очка действия.
    void PerformAction(Fighter& actor, const std::function<void()>& action);

    // Проверка перед действием союзника: идёт ход союзников, боец из свиты,
    // не повержен и имеет очко действия.
    void RequireAlliedAction(Fighter& actor);

    // Цель — живой противник.
    void RequireAliveEnemy(Fighter& target) const;

    // Есть ли боец среди живых союзников / противников.
    [[nodiscard]] bool IsAlly(const Fighter& fighter) const;
    [[nodiscard]] bool IsEnemy(const Fighter& fighter) const;
};

} // namespace combat
