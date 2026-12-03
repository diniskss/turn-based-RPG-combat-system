#pragma once

#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>

namespace combat
{

// Базовое исключение предметной области: нарушение правил боя и инвентаря.
// Наследник std::runtime_error: такие ошибки выявляются во время работы программы.
// Защищённый конструктор: снаружи создаётся не «просто ошибка боя», а конкретное её виду.
class CombatError : public std::runtime_error
{
protected:
    explicit CombatError(const std::string& message)
        : std::runtime_error{ message }
    {
    }
};

// Правило: в инвентаре не больше MAX_CAPACITY предметов.
class InventoryFullError final : public CombatError
{
public:
    explicit InventoryFullError(std::string_view inventoryName)
        : CombatError{ "inventory '" + std::string(inventoryName) + "' is full" }
    {
    }
};

// Правило: стоимость заклинания не может превышать текущий запас маны.
class NotEnoughManaError final : public CombatError
{
public:
    NotEnoughManaError(std::int32_t required, std::int32_t available)
        : CombatError{ "not enough mana: required " + std::to_string(required)
                       + ", available " + std::to_string(available) }
    {
    }
};

// Правило: величина (урон, лечение, бонус) должна быть положительной.
class InvalidAmountError final : public CombatError
{
public:
    explicit InvalidAmountError(std::int32_t amount)
        : CombatError{ "invalid amount: " + std::to_string(amount)
                       + ", a positive number is expected" }
    {
    }
};

} // namespace combat
