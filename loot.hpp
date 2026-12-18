#pragma once

#include <cstdint>
#include <iosfwd>
#include <string>
#include <variant>

#include "gold.hpp"

namespace combat
{

// Опыт: награда за победу в очках опыта.
struct Experience
{
    std::int32_t points{ 0 };
};

// Предмет, выпавший с побеждённого противника.
struct ItemDrop
{
    std::string name{ };
};

// Добыча с побеждённого противника: ровно одно значение из перечисленных типов.
// Gold — денежная сумма из ЛР 6. Набор видов добычи фиксирован, и в любой момент
// в варианте хранится ровно один тип, — поэтому variant, а не иерархия классов.
using Loot = std::variant<Gold, Experience, ItemDrop>;

// Помощник для std::visit: собирает несколько лямбд в один объект —
// их operator() становятся перегрузками одного оператора.
template <typename... Handlers>
struct Overloaded : Handlers...
{
    using Handlers::operator()...;
};

// Вывод добычи в поток. Внутри — std::visit: для каждого варианта своя лямбда.
std::ostream& operator<<(std::ostream& out, const Loot& loot);

} // namespace combat
