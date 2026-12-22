#include "loot.hpp"
#include <iostream>

namespace combat
{

std::ostream& operator<<(std::ostream& out, const Loot& loot)
{
    // std::visit вызывает ту лямбду, параметр которой совпадает с типом хранимого значения.
    // Если забыть обработать один из типов, программа не скомпилируется.
    const auto describe = Overloaded{
        [&out](const Gold& gold) { out << gold; },
        [&out](const Experience& experience) { out << experience.points << " XP"; },
        [&out](const ItemDrop& item) { out << "item '" << item.name << "'"; },
    };
    std::visit(describe, loot);
    // Лямбды захватили out по ссылке; describe уничтожается здесь, в той же области видимости, что и out.
    return out;
}

} // namespace combat
