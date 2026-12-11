#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>

#include "base_item.hpp"
#include "i_equipable.hpp"

namespace combat
{

// Оружие: повышает атаку бойца.
// Множественное наследование: состояние и поведение — от абстрактного класса
// BaseItem, контракт «можно экипировать» — от интерфейса IEquipable.
class Weapon : public BaseItem, public IEquipable
{
private:
    std::int32_t m_attackBonus;

public:
    // По умолчанию: тренировочное оружие новичка.
    Weapon();

    Weapon(std::string_view name, std::int32_t attackBonus, std::shared_ptr<Effect> effect);

    // Правило пяти: все пять операций указаны явно.
    Weapon(const Weapon& other) = default;            // глубокая копия (через BaseItem)
    Weapon(SharedEffectTag, const Weapon& other);     // поверхностная копия: общий эффект
    Weapon(Weapon&& other) noexcept = default;
    Weapon& operator=(const Weapon& other) = default;
    Weapon& operator=(Weapon&& other) noexcept = default;
    ~Weapon() noexcept override;

    // Чисто виртуальный метод базы: своя логика применения.
    void Apply(Fighter& target) const override;

    // Контракт интерфейса IEquipable: надеть оружие на бойца.
    void Equip(Fighter& bearer) const override;

    // Невиртуальный метод базы скрывается методом наследника: при вызове через
    // указатель или ссылку на BaseItem выполнится версия базы (раннее связывание).
    std::string_view GetKind() const;

    // Дополняет описание базового класса.
    std::string Describe() const override;

    // Два оружия равны, если совпадают название, эффект и бонус атаки —
    // та же формула, что в методе equals Java-части (ЛР 4).
    // Инвентарный номер — идентичность предмета, в равенстве он не участвует.
    // operator!= писать не нужно: в C++20 компилятор выводит его из ==.
    [[nodiscard]] bool operator==(const Weapon& other) const;

    [[nodiscard]] std::unique_ptr<BaseItem> Clone() const override;

    [[nodiscard]] std::int32_t GetAttackBonus() const;
};

} // namespace combat
