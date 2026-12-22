#pragma once

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "i_equipable.hpp"

namespace combat
{

class Fighter;

// Арсенал: стойка предметов ровно одного типа T.
// В отличие от Inventory (он хранит указатели на BaseItem и узнаёт тип предмета
// только во время работы), арсенал знает тип точно: weapons[0] — это Weapon&,
// и методы оружия доступны без dynamic_cast.
//
// Ограничение на тип — концепт: T должен быть наследником интерфейса IEquipable,
// то есть «предмет можно экипировать». Arsenal<Consumable> не скомпилируется.
//
// Шаблон целиком лежит в заголовочном файле: компилятору нужен весь текст,
// чтобы создать Arsenal<Weapon> там, где арсенал впервые встретился.
template <typename T>
requires std::derived_from<T, IEquipable>
class Arsenal
{
private:
    std::string m_name;
    std::vector<std::unique_ptr<T>> m_items;

public:
    explicit Arsenal(std::string_view name)
        : m_name(name)
    {
        std::cout << "[Arsenal] Created arsenal '" << m_name << "'\n";
    }

    // Не шаблонные методы: всё, что им нужно, задано параметром класса T.

    // Принимает предмет во владение.
    void Add(std::unique_ptr<T> item)
    {
        if (!item)
        {
            // Пустой указатель — ошибка программирования, как в Inventory::Add.
            throw std::invalid_argument("cannot add an empty item to '" + m_name + "'");
        }
        m_items.push_back(std::move(item));
        std::cout << "[Arsenal] item added to '" << m_name << "', now " << m_items.size() << "\n";
    }

    [[nodiscard]] std::string_view GetName() const
    {
        return m_name;
    }

    [[nodiscard]] std::size_t GetSize() const
    {
        return m_items.size();
    }

    // Доступ по индексу: возвращается ссылка ровно того типа, с которым создан арсенал.
    // at() проверяет границы: неверный индекс даёт std::out_of_range.
    T& operator[](std::size_t index)
    {
        return *m_items.at(index);
    }

    const T& operator[](std::size_t index) const
    {
        return *m_items.at(index);
    }

    // Надевает все предметы стойки на бойца: работает контракт IEquipable.
    // Ручной цикл заменён алгоритмом for_each.
    void EquipAll(Fighter& bearer) const
    {
        std::ranges::for_each(m_items, [&bearer](const auto& item) { item->Equip(bearer); });
    }

    // Отдаёт все предметы и остаётся пустым.
    std::vector<std::unique_ptr<T>> ReleaseAll()
    {
        return std::exchange(m_items, {});
    }

    // Шаблонный метод: у него свой параметр U, помимо параметра класса T.
    // Забирает все предметы из арсенала более узкого типа U (U — наследник T):
    // общий арсенал IEquipable может принять стойку оружия, а стойка оружия —
    // общий арсенал нет: среди его предметов может оказаться броня.
    template <typename U>
    requires std::derived_from<U, T>
    void TakeAllFrom(Arsenal<U>& other)
    {
        auto taken = other.ReleaseAll();
        // back_inserter при каждой записи вызывает m_items.push_back(...):
        // элементы перемещаются, а не копируются — unique_ptr копировать нельзя.
        std::ranges::move(taken, std::back_inserter(m_items));
        std::cout << "[Arsenal] '" << m_name << "' took from '" << other.GetName()
                  << "': " << taken.size() << "\n";
    }
};

} // namespace combat
