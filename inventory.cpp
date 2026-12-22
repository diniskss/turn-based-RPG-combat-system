#include "inventory.hpp"
#include <iostream>
#include <stdexcept>

#include "errors.hpp"

namespace combat
{

Inventory::Inventory(std::string_view name)
    : m_name(name)
{
}

std::string_view Inventory::GetName() const
{
    return m_name;
}

void Inventory::Add(std::unique_ptr<BaseItem> item)
{
    if (!item)
    {
        // Пустой указатель — ошибка программирования (std::logic_error),
        // а не нарушение правил предметной области.
        throw std::invalid_argument("cannot add an empty item to '" + m_name + "'");
    }
    // Правило: в инвентаре не больше MAX_CAPACITY предметов.
    // Предмет передан по значению: при отказе он уничтожается вместе с параметром.
    if (m_items.size() >= MAX_CAPACITY)
    {
        throw InventoryFullError{ m_name };
    }

    std::cout << "  '" << item->GetName() << "' added to '" << m_name << "' ("
              << m_items.size() + 1 << " of " << MAX_CAPACITY << ")\n";
    m_items.push_back(std::move(item));
}

bool Inventory::IsFull() const
{
    return m_items.size() >= MAX_CAPACITY;
}

void Inventory::AddClone(const BaseItem& item)
{
    // Правило: в инвентаре не больше MAX_CAPACITY предметов.
    if (m_items.size() >= MAX_CAPACITY)
    {
        throw InventoryFullError{ m_name };
    }

    // Виртуальный Clone(): копию нужного типа делает сам предмет.
    m_items.push_back(item.Clone());
    std::cout << "  clone of '" << item.GetName() << "' added to '" << m_name << "'\n";
}

bool Inventory::Remove(const BaseItem& item)
{
    // Предметы различаются по инвентарному номеру: удаляется ровно тот, что передан.
    const auto removed = std::erase_if(m_items, [&item](const auto& owned)
                                       { return owned->GetItemNumber() == item.GetItemNumber(); });
    return removed > 0;
}

std::size_t Inventory::GetSize() const
{
    return m_items.size();
}

void Inventory::PrintContents() const
{
    std::cout << "Inventory '" << m_name << "' contains " << m_items.size()
              << " of " << MAX_CAPACITY << ":\n";
    // Указатель на базовый класс: operator<< печатает предмет через виртуальный Describe().
    std::ranges::for_each(m_items, [](const auto& item) { std::cout << "  - " << *item << "\n"; });
}

std::vector<std::string> Inventory::FindByName(std::string_view query) const
{
    std::vector<std::string> found;
    // Представление: фильтр и преобразование выполняются на лету, при копировании, ничего не копируя.
    auto descriptions = m_items
        | std::views::filter([query](const auto& item)
                             { return item->GetName().find(query) != std::string_view::npos; })
        | std::views::transform([](const auto& item) { return item->Describe(); });
    // back_inserter при каждой записи вызывает found.push_back(...).
    std::ranges::copy(descriptions, std::back_inserter(found));
    return found;
}

// Первая версия перегрузки: аргумент — строка, поиск по названию.
const BaseItem* Inventory::Find(std::string_view name) const
{
    // find_if возвращает итератор на найденный элемент или end(), если ничего не нашлось.
    const auto found = std::ranges::find_if(m_items, [name](const auto& item) { return item->GetName() == name; });
    return found != m_items.end() ? found->get() : nullptr;
}

// Вторая версия перегрузки: аргумент — число, поиск по инвентарному номеру.
const BaseItem* Inventory::Find(std::int32_t itemNumber) const
{
    // Третий аргумент — проекция: по какому значению сравнивать элементы.
    const auto found = std::ranges::find(m_items, itemNumber, [](const auto& item) { return item->GetItemNumber(); });
    return found != m_items.end() ? found->get() : nullptr;
}

void Inventory::SortByName()
{
    // Правило сравнения — по умолчанию (меньше), а проекция говорит, что сравниваются названия,
    // а не сами unique_ptr.
    std::ranges::sort(m_items, {}, [](const auto& item) { return item->GetName(); });
    std::cout << "Inventory '" << m_name << "' is sorted by name\n";
}

std::vector<const BaseItem*> Inventory::Items() const
{
    std::vector<const BaseItem*> pointers;
    // unique_ptr не копируется, поэтому копируются обычные указатели:
    // представление превращает каждый unique_ptr в результат item.get().
    const auto rawPointers = m_items | std::views::transform([](const auto& item) { return item.get(); });
    std::ranges::copy(rawPointers, std::back_inserter(pointers));
    return pointers;
}

std::size_t Inventory::RemoveWithoutEffect()
{
    // remove_if ничего не удаляет: он передвигает оставшиеся элементы в начало
    // и возвращает границу. Удаляет хвост метод erase контейнера.
    const auto removed = std::ranges::remove_if(m_items, [](const auto& item)
                                                { return item->GetEffect().GetDuration() == 0; });
    const auto count = removed.size();
    m_items.erase(removed.begin(), removed.end());
    return count;
}

} // namespace combat
