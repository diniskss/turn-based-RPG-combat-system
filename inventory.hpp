#pragma once

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <memory>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

#include "base_item.hpp"

namespace combat
{

// Инвентарь: общее хранилище предметов свиты.
// Владеет предметами (std::unique_ptr<BaseItem>) и работает с ними
// только через указатель на базовый класс.
//
// Контейнер — std::vector<std::unique_ptr<BaseItem>>: в нём лежат объекты
// разных классов иерархии (Weapon, Armor, Consumable), и все они проходят
// через указатель на базовый класс. Vector выбран потому, что предметы
// добавляются в конец и к ним обращаются по номеру — обе операции быстрые.
// Ручных циклов по предметам нет: поиск, сортировку, печать и удаление делают алгоритмы.
class Inventory
{
public:
    // Правило предметной области: в инвентаре не больше MAX_CAPACITY предметов.
    static constexpr std::size_t MAX_CAPACITY = 8;

    // Порог «долгого» эффекта, если для инвентаря не задан другой.
    static constexpr std::int32_t DEFAULT_LONG_EFFECT_ROUNDS = 3;

private:
    std::string m_name;
    std::vector<std::unique_ptr<BaseItem>> m_items;

    // Правило предметной области: эффект дольше этого числа раундов считается долгим.
    std::int32_t m_longEffectRounds;

public:
    // longEffectRounds — порог долгого эффекта для этого инвентаря.
    explicit Inventory(std::string_view name,
                       std::int32_t longEffectRounds = DEFAULT_LONG_EFFECT_ROUNDS);

    // Правило пяти: все пять операций указаны явно.
    // Копировать инвентарь нельзя: каждый предмет принадлежит ровно одному инвентарю.
    Inventory(const Inventory&) = delete;
    Inventory(Inventory&&) noexcept = default;
    Inventory& operator=(const Inventory&) = delete;
    Inventory& operator=(Inventory&&) noexcept = default;
    ~Inventory() = default;

    // Принимает предмет во владение: параметр передаётся по значению,
    // поэтому при отказе предмет уничтожается вместе с параметром.
    // Нарушение правила (инвентарь полон) — исключение InventoryFullError.
    void Add(std::unique_ptr<BaseItem> item);

    // Проверка правила: инвентарь заполнен, добавить предмет нельзя.
    [[nodiscard]] bool IsFull() const;

    // Кладёт глубокую копию предмета: копию делает сам предмет (Clone).
    // Нарушение правила — исключение InventoryFullError.
    void AddClone(const BaseItem& item);

    [[nodiscard]] std::size_t GetSize() const;

    // Порог долгого эффекта этого инвентаря.
    [[nodiscard]] std::int32_t GetLongEffectRounds() const;

    // Полиморфизм: Describe() выбирается по фактическому типу предмета.
    void PrintContents() const;

    // Описания предметов, в названии которых встречается подстрока query.
    [[nodiscard]] std::vector<std::string> FindByName(std::string_view query) const;

    // Перегрузка: имя действия одно — «найти», а ключи поиска разные.
    // Версия выбирается при компиляции по типу аргумента, а не во время работы.
    // Если предмета нет — nullptr.

    // Поиск по названию (точное совпадение).
    [[nodiscard]] const BaseItem* Find(std::string_view name) const;

    // Поиск по инвентарному номеру.
    [[nodiscard]] const BaseItem* Find(std::int32_t itemNumber) const;

    // Сортирует предметы по названию.
    void SortByName();

    // Подборка без передачи владения: обычные указатели на все предметы.
    // Инвентарь остаётся владельцем, подборка только смотрит на предметы.
    // Добавление и сортировка предметы не перемещают (vector хранит unique_ptr),
    // но удаление их уничтожает: после RemoveWithoutEffect и RemoveIf указатели
    // на удалённые предметы недействительны — создайте подборку заново.
    [[nodiscard]] std::vector<const BaseItem*> Items() const;

    // Есть ли предмет с долгим эффектом (дольше m_longEffectRounds раундов).
    [[nodiscard]] bool HasLongEffect() const;

    // Убирает предметы без эффекта (0 раундов) и возвращает, сколько их было.
    // Удалённые предметы уничтожаются: инвентарь ими владел.
    std::size_t RemoveWithoutEffect();

    // Убирает предметы, для которых предикат возвращает true, и возвращает, сколько их было.
    template <std::predicate<const BaseItem&> Pred>
    std::size_t RemoveIf(Pred pred)
    {
        // std::erase_if (C++20) — то же, что remove_if + erase, одной функцией.
        return std::erase_if(m_items, [&pred](const auto& item) { return pred(*item); });
    }
};

} // namespace combat
