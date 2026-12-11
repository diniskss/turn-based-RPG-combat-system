#include <cstdint>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>

#include "arsenal.hpp"
#include "armor.hpp"
#include "base_item.hpp"
#include "consumable.hpp"
#include "demos.hpp"
#include "effect.hpp"
#include "fighter.hpp"
#include "gold.hpp"
#include "hit_chance.hpp"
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
    using combat::Fighter;
    using combat::Gold;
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
    std::cout << "Find(\"Knight Armor\"): " << *byName << "\n";
    std::cout << "Find(1):             " << *byNumber << "\n";

    // Версию выбирает тип аргумента, а не его значение: "1" — это название,
    // и предмета с таким названием в инвентаре нет.
    if (stash.Find("1") == nullptr)
    {
        std::cout << "Find(\"1\"): not found, \"1\" is treated as a name\n";
    }

    // ---------- 2. Перегрузка операторов ----------
    // Оператор — это функция с именем operator+ , operator== и т. д.
    // По выводу видно, что операторы делают то, что от них ожидают: + складывает, == сравнивает.
    PrintHeader("2. Operators: Gold (*, +, +=, comparisons) and Weapon (==)");
    const Gold reward{ 25 };                   // награда за одну победу
    const Gold bonus{ 10 };
    const Gold earned = reward * 3 + bonus;   // 75 + 10 = 85: сначала operator*, затем operator+
    std::cout << "reward * 3 + bonus: " << earned << "\n";
    std::cout << "3 * reward:           " << 3 * reward << "\n";

    Gold purse{ 100 };
    purse += earned;                           // operator+= меняет сам кошелёк
    std::cout << "purse after reward:   " << purse << "\n";

    std::cout << std::boolalpha;               // печатать true и false, а не 1 и 0
    const Gold price{ 185 };
    std::cout << "purse >= price (enough gold): " << (purse >= price) << "\n";
    std::cout << "purse == Gold{ 185 }:        " << (purse == Gold{ 185 }) << "\n";
    std::cout << "purse < price:               " << (purse < price) << "\n";

    // Сравнение оружия: равны, когда совпадают название, эффект и бонус атаки.
    Weapon axe("Ice Axe", 12, std::make_shared<Effect>("Freeze", 2));
    Weapon twin("Ice Axe", 12, std::make_shared<Effect>("Freeze", 2));
    Weapon starter;                            // тренировочный меч новичка
    std::cout << "axe == twin (same name, effect and bonus): " << (axe == twin) << "\n";
    std::cout << "axe == starter:                          " << (axe == starter) << "\n";
    std::cout << "axe != starter (derived from ==):        " << (axe != starter) << "\n";

    // ---------- 3. Дружественные функции ----------
    // Оператор вывода не может быть методом: левый операнд у него — поток.
    // Золоту нужен доступ к закрытому полю, поэтому класс объявляет оператор другом.
    PrintHeader("3. Friend functions: operator<<");
    std::cout << "purse through the friend operator<<: " << purse << "\n";

    // Для иерархии предметов friend не нужен: Describe() открытый.
    // Оператор принимает ссылку на абстрактный BaseItem, а описание настоящего
    // типа даёт виртуальный Describe(): один и тот же оператор печатает
    // и оружие, и броню, и зелье.
    const std::unique_ptr<BaseItem> asWeapon = std::make_unique<Weapon>("Fire Sword", 15,
                                                                        std::make_shared<Effect>("Bleeding", 3));
    const std::unique_ptr<BaseItem> asArmor = std::make_unique<Armor>("Knight Armor", 12,
                                                                      std::make_shared<Effect>("Protection", 2));
    const std::unique_ptr<BaseItem> asPotion = std::make_unique<Consumable>("Health Potion", 40,
                                                                            std::make_shared<Effect>("Regeneration", 2));
    std::cout << "through BaseItem&: " << *asWeapon << "\n";
    std::cout << "through BaseItem&: " << *asArmor << "\n";
    std::cout << "through BaseItem&: " << *asPotion << "\n";
    stash.PrintContents();   // PrintContents тоже печатает предметы через operator<<

    // ---------- 4. Шаблонная функция ----------
    // Формула одна, а типы аргументов разные: int и double.
    // Для каждого типа компилятор создаёт свою версию функции — инстанцирование.
    PrintHeader("4. Function template HitChance (concept Numeric)");
    std::cout << "int:    attack 37   vs defense 12  : " << combat::HitChance(37, 12)
              << "% (HitChance<int>)\n";
    std::cout << "double: attack 37.5 vs defense 12.5: " << combat::HitChance(37.5, 12.5)
              << "% (HitChance<double>)\n";
    // Три вызова, которые не компилируются. Концепт отклоняет неподходящий тип сразу
    // и называет причину (constraints not satisfied).
    // combat::HitChance(std::string{ "37" }, std::string{ "12" });   // строка — не число
    // combat::HitChance(Gold{ 37 }, Gold{ 12 });                     // золото — значимый тип, но не число
    // combat::HitChance(37, 12.5);                                    // типы разные: T не выводится однозначно

    // ---------- 5. Шаблонный класс ----------
    // Класс с параметром T: для каждого типа компилятор создаёт свой класс.
    // Ограничение std::derived_from<T, IEquipable>: в арсенал кладут только экипируемое.
    PrintHeader("5. Class template Arsenal<T> (T is derived from IEquipable)");
    combat::Arsenal<Weapon> weapons("Weapons");
    weapons.Add(std::make_unique<Weapon>("Fire Sword", 15, std::make_shared<Effect>("Bleeding", 3)));
    weapons.Add(std::make_unique<Weapon>("Wooden Sword", 1, std::make_shared<Effect>("None", 0)));
    combat::Arsenal<Armor> armors("Armors");
    armors.Add(std::make_unique<Armor>("Knight Armor", 12, std::make_shared<Effect>("Protection", 2)));

    // Тип известен точно: weapons[0] — это Weapon&, метод оружия доступен без dynamic_cast.
    std::cout << weapons[0] << " (attack bonus " << weapons[0].GetAttackBonus() << ")\n";
    std::cout << armors[0] << "\n";
    const combat::Arsenal<Weapon>& view = weapons;   // константная ссылка: работает const operator[]
    std::cout << view[1] << "\n";

    // Обычные методы: и Add, и EquipAll работают с типом T, заданным при создании арсенала.
    Fighter hero(1, 100, 50, 1, "Fireball", 20, 37, 12);
    weapons.EquipAll(hero);   // контракт IEquipable: каждый предмет надевается сам
    armors.EquipAll(hero);

    // Общий арсенал: T — сам интерфейс. Шаблонный метод TakeAllFrom забирает предметы
    // из арсеналов с более узким типом (его параметр U — наследник T).
    combat::Arsenal<combat::IEquipable> general("General");
    general.TakeAllFrom(weapons);   // U = Weapon — наследник IEquipable
    general.TakeAllFrom(armors);    // U = Armor
    std::cout << "general: " << general.GetSize() << ", weapons: " << weapons.GetSize()
              << ", armors: " << armors.GetSize() << "\n";

    // ReleaseAll отдаёт все предметы и оставляет арсенал пустым.
    const auto released = general.ReleaseAll();
    std::cout << "general after ReleaseAll: " << general.GetSize() << ", released " << released.size() << "\n";

    // Две строки, которые не компилируются:
    // weapons.TakeAllFrom(general);   // U = IEquipable не наследник Weapon
    // combat::Arsenal<Consumable> potions("Potions");   // Consumable не реализует IEquipable

    std::cout << "\n=== Program finished ===\n";
    return 0;
}
