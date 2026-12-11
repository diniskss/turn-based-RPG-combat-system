#pragma once

#include <concepts>
#include <stdexcept>

namespace combat
{

// Концепт: тип — целое число или число с плавающей точкой.
// Требование к типу проверяется при компиляции: шаблон с другим типом не скомпилируется.
template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

// Шаблонная функция (не в классе): шанс попасть по противнику.
// Правило игры: шанс = атака / (атака + защита) * 100.
// Компилятор выводит T из аргументов и создаёт отдельную версию функции на каждый тип.
template <Numeric T>
[[nodiscard]] double HitChance(T attack, T defense)
{
    if (attack + defense == 0)
    {
        // Нулевой знаменатель — ошибка в данных, а не нарушение правил боя.
        throw std::invalid_argument{ "HitChance: attack + defense == 0" };
    }
    return 100.0 * static_cast<double>(attack) / static_cast<double>(attack + defense);
}

} // namespace combat
