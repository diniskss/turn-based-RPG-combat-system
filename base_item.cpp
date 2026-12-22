#include "base_item.hpp"

#include <ostream>

#include "fighter.hpp"
#include "inventory.hpp"

namespace combat
{

BaseItem::BaseItem(std::string_view name, std::shared_ptr<Effect> effect)
    : m_itemNumber(++m_createdCount)
    , m_name(name)
    // У предмета всегда есть эффект: если эффект не задан, подставляется нейтральный «None».
    , m_effect(effect ? std::move(effect) : std::make_shared<Effect>("None", 0))
{
}

BaseItem::BaseItem(const BaseItem& other)
    // Копия — новый предмет в игре, она получает свой номер.
    : m_itemNumber(++m_createdCount)
    , m_name(other.m_name)
    // Глубокая копия: свой экземпляр эффекта, а не общий указатель на чужой.
    , m_effect(other.m_effect ? std::make_shared<Effect>(*other.m_effect)
                               : std::make_shared<Effect>("None", 0))
{
}

BaseItem::BaseItem(SharedEffectTag, const BaseItem& other)
    : m_itemNumber(++m_createdCount)
    , m_name(other.m_name)
    // Поверхностная копия: копируется только указатель, эффект остаётся общим.
    , m_effect(other.m_effect)
{
}

BaseItem::BaseItem(BaseItem&& other) noexcept
    // Перемещение не создаёт новый предмет: номер переходит вместе с содержимым.
    : m_itemNumber(other.m_itemNumber)
    , m_name(std::move(other.m_name))
    , m_effect(std::move(other.m_effect))
{
    other.m_itemNumber = 0;
}

BaseItem& BaseItem::operator=(const BaseItem& other)
{
    // this: проверка самоприсваивания — item = item ничего не копирует.
    if (this == &other)
    {
        return *this;
    }

    m_name = other.m_name;
    // Глубокое присваивание: свой экземпляр эффекта, старый освобождается присваиванием.
    m_effect = other.m_effect ? std::make_shared<Effect>(*other.m_effect)
                              : std::make_shared<Effect>("None", 0);

    // this: возврат самого объекта позволяет писать цепочку a = b = c.
    return *this;
}

BaseItem& BaseItem::operator=(BaseItem&& other) noexcept
{
    if (this != &other)
    {
        m_itemNumber = other.m_itemNumber;
        m_name = std::move(other.m_name);
        m_effect = std::move(other.m_effect);
        other.m_itemNumber = 0;
    }

    return *this;
}

BaseItem::~BaseItem() noexcept = default;

std::string_view BaseItem::GetKind() const
{
    return "item";
}

std::string BaseItem::Describe() const
{
    return Header() + ", effect: " + (m_effect ? m_effect->Describe() : "none");
}

std::int32_t BaseItem::GetItemNumber() const
{
    return m_itemNumber;
}

std::string_view BaseItem::GetName() const
{
    return m_name;
}

std::int32_t BaseItem::GetEffectOwnerCount() const
{
    return static_cast<std::int32_t>(m_effect.use_count());
}

const Effect& BaseItem::GetEffect() const
{
    return *m_effect;
}

Effect& BaseItem::GetEffect()
{
    return *m_effect;
}

void BaseItem::StoreCopyIn(Inventory& inventory) const
{
    // this: предмет передаёт себя (*this) инвентарю, а инвентарь кладёт его копию.
    // Полный инвентарь создаёт исключение InventoryFullError.
    inventory.AddClone(*this);
}

std::int32_t BaseItem::GetCreatedCount()
{
    return m_createdCount;
}

std::string BaseItem::Header() const
{
    return "#" + std::to_string(m_itemNumber) + " '" + m_name + "'";
}

std::ostream& operator<<(std::ostream& out, const BaseItem& item)
{
    // Позднее связывание: для оружия выполнится Weapon::Describe(), для брони Armor::Describe().
    return out << item.Describe();
}

} // namespace combat
