#pragma once

#include <string_view>

namespace combat
{

class Fighter;

// Интерфейс «экипируемый»: контракт предмета, который боец может надеть.
// В C++ интерфейс — это абстрактный класс, в котором только чисто виртуальные
// методы и виртуальный деструктор; полей нет.
// Контракт реализуют Weapon и Armor; Consumable не экипируется.
class IEquipable
{
public:
    virtual ~IEquipable() noexcept = default;

    // Надеть предмет на бойца: выполнение контракта берёт на себя наследник.
    virtual void Equip(Fighter& bearer) const = 0;
};

} // namespace combat
