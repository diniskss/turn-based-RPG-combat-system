#pragma once

#include <functional>

#include "gold.hpp"

namespace combat
{

class Fighter;

// Правило награды за победу: одна функция «побеждённый боец → золото».
// В ЛР 5 поведение задавалось объектом — наследником интерфейса IAttackStyle.
// Если поведение — одна функция, её можно хранить в поле std::function и задавать лямбдой.
class RewardCalculator
{
private:
    // Хранит всё, что можно вызвать с const Fighter& и получить Gold:
    // лямбду, обычную функцию, функциональный объект.
    // Пустой std::function при вызове бросил бы std::bad_function_call.
    std::function<Gold(const Fighter&)> m_rule;

public:
    RewardCalculator() = delete;

    // Правило задаётся лямбдой при создании.
    explicit RewardCalculator(std::function<Gold(const Fighter&)> rule);

    // Правило нуля: поле std::function само умеет копироваться, перемещаться и освобождаться,
    // поэтому ни одна из пяти специальных операций не написана.

    // Динамическое конфигурирование: замена правила другой лямбдой во время работы.
    void SetRule(std::function<Gold(const Fighter&)> rule);

    // Считает награду за победу над бойцом defeated по текущему правилу.
    [[nodiscard]] Gold RewardFor(const Fighter& defeated) const;
};

} // namespace combat
