#include <cstdint>
#include <iostream>
#include <memory>
#include <string_view>

#include "armor.hpp"
#include "base_item.hpp"
#include "consumable.hpp"
#include "demos.hpp"
#include "effect.hpp"
#include "inventory.hpp"
#include "weapon.hpp"

namespace
{

void PrintHeader(std::string_view title)
{
    std::cout << "\n=== " << title << " ===\n";
}

} // namespace

// argc — сколько слов написано в командной строке, argv — сами слова.
// argv[0] — имя программы, argv[1] — первое слово после него.
int main(int argc, char* argv[])
{
    // Без аргументов запускается демонстрация ЛР 6, с аргументом lab5 — демонстрация ЛР 5.
    if (argc > 1 && std::string_view{ argv[1] } == "lab5")
    {
        combat::RunPolymorphismDemo();
        return 0;
    }

    using combat::Armor;
    using combat::BaseItem;
    using combat::Consumable;
    using combat::Effect;
    using combat::Inventory;
    using combat::Weapon;

    // ---------- 1. Перегрузка функций ----------
    // У двух методов одно имя Find, но разные параметры.
    // Какой из них вызвать, компилятор решает по типу аргумента ещё до запуска программы.
    PrintHeader("1. Overloading: Inventory::Find by name and by item number");
    Inventory stash("Stash");
    stash.Add(std::make_unique<Weapon>("Ice Axe", 12, std::make_shared<Effect>("Freeze", 2)));
    stash.Add(std::make_unique<Armor>("Knight Armor", 12, std::make_shared<Effect>("Protection", 2)));
    stash.Add(std::make_unique<Consumable>("Health Potion", 40, std::make_shared<Effect>("Regeneration", 2)));

    const BaseItem* byName = stash.Find("Knight Armor");   // аргумент — строка: поиск по названию
    const BaseItem* byNumber = stash.Find(1);              // аргумент — число: поиск по номеру
    std::cout << "Find(\"Knight Armor\"): " << byName->Describe() << "\n";
    std::cout << "Find(1):             " << byNumber->Describe() << "\n";

    // Версию выбирает тип аргумента, а не его значение: "1" — это название,
    // и предмета с таким названием в инвентаре нет.
    if (stash.Find("1") == nullptr)
    {
        std::cout << "Find(\"1\"): not found, \"1\" is treated as a name\n";
    }

    std::cout << "\n=== Program finished ===\n";
    return 0;
}
