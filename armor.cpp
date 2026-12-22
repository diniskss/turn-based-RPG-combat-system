#include "armor.hpp"

#include "fighter.hpp"

namespace combat
{

Armor::Armor()
    // Конструктор базового класса вызывается в списке инициализации.
    : BaseItem("Cloth Shirt", std::make_shared<Effect>("None", 0))
    , m_defenseBonus(1)
{
}

Armor::Armor(std::string_view name, std::int32_t defenseBonus, std::shared_ptr<Effect> effect)
    // Сначала — конструктор базового класса, затем — поле наследника.
    : BaseItem(name, std::move(effect))
    , m_defenseBonus(defenseBonus < 0 ? 0 : defenseBonus)
{
}

Armor::Armor(SharedEffectTag, const Armor& other)
    : BaseItem(SharedEffectTag{}, other)
    , m_defenseBonus(other.m_defenseBonus)
{
}

Armor::~Armor() noexcept = default;

void Armor::Apply(Fighter& target) const
{
    target.IncreaseDefense(m_defenseBonus);
}

void Armor::Equip(Fighter& bearer) const
{
    // Контракт интерфейса: надеть броню — значит применить её бонус к защите.
    bearer.IncreaseDefense(m_defenseBonus);
}

std::string_view Armor::GetKind() const
{
    // Скрывает BaseItem::GetKind: выбирается по типу ссылки или указателя.
    return "armor";
}

std::string Armor::Describe() const
{
    // Полностью заменяет описание базового класса — без вызова BaseItem::Describe().
    // Общую часть наследник берёт из protected-метода Header().
    return "Armor " + Header() + ": defense +" + std::to_string(m_defenseBonus)
           + ", effect '" + std::string(GetEffect().GetName()) + "'";
}

std::unique_ptr<BaseItem> Armor::Clone() const
{
    return std::make_unique<Armor>(*this);
}

std::int32_t Armor::GetDefenseBonus() const
{
    return m_defenseBonus;
}

} // namespace combat
