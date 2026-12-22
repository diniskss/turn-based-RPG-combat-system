#pragma once

#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>

namespace combat
{

// Базовое исключение предметной области: нарушение правил боя и инвентаря.
// Наследник std::runtime_error: такие ошибки выявляются во время работы программы.
// Защищённый конструктор: снаружи создаётся не «просто ошибка боя», а конкретный её вид.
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

// Правило 6: за раунд боец не может потратить больше очков действия, чем ему начислено.
class NoActionPointsError final : public CombatError
{
public:
    explicit NoActionPointsError(std::int32_t fighterId)
        : CombatError{ "fighter " + std::to_string(fighterId) + " has no action points left" }
    {
    }
};

// Правило 1: поверженный боец не совершает ходов и не может быть выбран целью.
class DefeatedFighterError final : public CombatError
{
public:
    explicit DefeatedFighterError(std::int32_t fighterId)
        : CombatError{ "fighter " + std::to_string(fighterId) + " is defeated" }
    {
    }
};

// Правило 3: в одном слоте экипировки стоит ровно один предмет.
class SlotOccupiedError final : public CombatError
{
public:
    SlotOccupiedError(std::int32_t fighterId, std::string_view slot)
        : CombatError{ "fighter " + std::to_string(fighterId) + " already has a "
                       + std::string(slot) + " equipped" }
    {
    }
};

// Предмет с таким названием в инвентаре не найден.
class ItemNotFoundError final : public CombatError
{
public:
    ItemNotFoundError(std::string_view itemName, std::string_view inventoryName)
        : CombatError{ "item '" + std::string(itemName) + "' is not found in inventory '"
                       + std::string(inventoryName) + "'" }
    {
    }
};

} // namespace combat
