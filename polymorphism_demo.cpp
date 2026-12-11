#include <cstddef>
#include <cstdint>
#include <iostream>
#include <memory>
#include <stdexcept>

#include "armor.hpp"
#include "attack_style.hpp"
#include "base_item.hpp"
#include "consumable.hpp"
#include "demos.hpp"
#include "effect.hpp"
#include "errors.hpp"
#include "fighter.hpp"
#include "i_equipable.hpp"
#include "inventory.hpp"
#include "weapon.hpp"

namespace
{

void PrintHeader(std::string_view title)
{
    std::cout << "\n=== " << title << " ===\n";
}

// Функция работает через интерфейс и не знает конкретных классов предметов:
// подойдёт и Weapon, и Armor, и любой будущий класс, реализующий IEquipable.
void EquipTo(combat::Fighter& bearer, const combat::IEquipable& item)
{
    item.Equip(bearer);
}

// Проверка типа во время выполнения: экипировать можно только то, что
// реализует IEquipable. dynamic_cast к указателю возвращает nullptr,
// если объект не того типа.
void TryEquip(combat::Fighter& bearer, combat::BaseItem& item)
{
    if (auto* equipable = dynamic_cast<combat::IEquipable*>(&item))
    {
        std::cout << "'" << item.GetName() << "' implements IEquipable, equipping\n";
        equipable->Equip(bearer);
    }
    else
    {
        std::cout << "'" << item.GetName() << "' does not implement IEquipable,"
                  << " it cannot be equipped\n";
    }
}

} // namespace

namespace combat
{

// Демонстрация ЛР 5: динамический полиморфизм (интерфейс, множественное
// наследование, раннее и позднее связывание, dynamic_cast, конфигурирование,
// исключения). Текст тот же, что был в main.cpp до ЛР 6.
void RunPolymorphismDemo()
{
    using combat::Armor;
    using combat::BaseItem;
    using combat::Consumable;
    using combat::CriticalAttack;
    using combat::Effect;
    using combat::Fighter;
    using combat::Inventory;
    using combat::NormalAttack;
    using combat::Weapon;

    const auto hero = std::make_shared<Fighter>(1, 100, 50, 1, "Fireball", 20, 10, 5);
    const auto enemy = std::make_shared<Fighter>(2, 80, 30, 1, "Ice Lance", 40, 8, 3);

    // ---------- 1. Интерфейс ----------
    // Контракт «можно экипировать» без состояния и без реализации.
    // EquipTo знает только контракт: один и тот же вызов работает с разными классами.
    PrintHeader("1. Interface IEquipable: a function works through the contract");
    Weapon sword("Fire Sword", 15, std::make_shared<Effect>("Bleeding", 3));
    const Armor plate("Knight Armor", 12, std::make_shared<Effect>("Protection", 2));
    EquipTo(*hero, sword);   // Weapon выполняет контракт
    EquipTo(*hero, plate);   // Armor выполняет тот же контракт

    // ---------- 2. Множественное наследование ----------
    // Weapon и Armor наследуются от абстрактного класса BaseItem и от интерфейса.
    PrintHeader("2. Multiple inheritance: BaseItem + IEquipable");
    BaseItem* asBase = &sword;                // указатель на базовую часть объекта
    combat::IEquipable* asInterface = &sword; // указатель на интерфейсную часть
    std::cout << "Weapon inherits BaseItem and IEquipable:\n";
    std::cout << "  asBase == dynamic_cast<BaseItem*>(asInterface): "
              << (asBase == dynamic_cast<BaseItem*>(asInterface)) << " (same object)\n";

    // ---------- 3. Раннее и позднее связывание ----------
    PrintHeader("3. Early and late binding through a base pointer");
    const std::unique_ptr<BaseItem> item = std::make_unique<Weapon>("Ice Axe", 12,
                                                                    std::make_shared<Effect>("Freeze", 2));    // Раннее связывание: GetKind невиртуальный, версия выбирается при компиляции
    // по типу указателя (BaseItem), хотя в объекте лежит Weapon.
    std::cout << "item->GetKind():   '" << item->GetKind() << "' (early binding: BaseItem version)\n";
    // Позднее связывание: Describe виртуальный, версия выбирается во время работы
    // по фактическому типу объекта.
    std::cout << "item->Describe():  '" << item->Describe() << "' (late binding: Weapon version)\n";
    // Через ссылку на Weapon выполняется скрывающая версия GetKind.
    const Weapon& weaponRef = static_cast<Weapon&>(*item);
    std::cout << "weaponRef.GetKind(): '" << weaponRef.GetKind() << "' (hiding version of Weapon)\n";

    // ---------- 4. Проверка типа во время выполнения ----------
    PrintHeader("4. dynamic_cast: only IEquipable items can be equipped");
    TryEquip(*hero, *item);
    Consumable potion("Health Potion", 40, std::make_shared<Effect>("Regeneration", 2));
    TryEquip(*hero, potion);   // Consumable не реализует интерфейс

    // ---------- 5. Конфигурирование ----------
    // Объект поведения (стиль атаки) задаётся при создании (статическое
    // конфигурирование) и может быть заменён во время работы (динамическое).
    PrintHeader("5. Configuration: the attack behavior is another object");
    std::cout << "style at creation: '" << hero->AttackStyleName() << "' (static configuration)\n";
    hero->Attack(*enemy);    // NormalAttack: урон равен атаке
    hero->SetAttackStyle(std::make_unique<CriticalAttack>());
    hero->Attack(*enemy);    // CriticalAttack: двойной урон
    std::cout << "style after replacement: '" << hero->AttackStyleName() << "'\n";

    // ---------- 6. Исключения ----------
    // Проверки правил из ЛР 4, которые раньше молча отказывали, теперь создают исключения.
    // Обработчики идут от частного типа к общему и перехватывают по const&.
    PrintHeader("6. Exceptions: violations of domain rules");

    // Успешное действие и нарушение правила «маны не хватает».
    // Маны 50, стоимость 20: первые два каста успешны, третий создаёт исключение.
    try
    {
        hero->CastSpell();
        hero->CastSpell();
        hero->CastSpell();   // мана кончилась: NotEnoughManaError
    }
    catch (const combat::NotEnoughManaError& error)   // частный тип — первым
    {
        std::cout << "caught NotEnoughManaError: " << error.what() << "\n";
    }
    catch (const combat::CombatError& error)          // общий для предметной области
    {
        std::cout << "caught CombatError: " << error.what() << "\n";
    }

    // Нарушение правила «величина должна быть положительной».
    try
    {
        hero->RestoreHealth(-5);
    }
    catch (const combat::InvalidAmountError& error)   // частный тип — первым
    {
        std::cout << "caught InvalidAmountError: " << error.what() << "\n";
    }
    catch (const combat::CombatError& error)          // общий — последним
    {
        std::cout << "caught CombatError: " << error.what() << "\n";
    }
    hero->RestoreHealth(10);   // корректное значение: исключения нет

    // Нарушение правила «инвентарь не больше MAX_CAPACITY».
    Inventory stash("Stash");
    stash.Add(std::make_unique<Consumable>("Mana Potion", 30, std::make_shared<Effect>("Clarity", 1)));
    try
    {
        for (std::size_t slot = stash.GetSize(); slot < Inventory::MAX_CAPACITY; ++slot)
        {
            stash.Add(std::make_unique<Consumable>("Small Potion", 5,
                                                   std::make_shared<Effect>("None", 0)));
        }
        std::cout << "inventory is full: " << stash.IsFull() << "\n";
        stash.Add(std::make_unique<Weapon>("Spare Sword", 1, std::make_shared<Effect>("None", 0)));
    }
    catch (const combat::InventoryFullError& error)   // частный тип — первым
    {
        std::cout << "caught InventoryFullError: " << error.what() << "\n";
    }
    catch (const combat::CombatError& error)          // общий — последним
    {
        std::cout << "caught CombatError: " << error.what() << "\n";
    }

    // Ошибка программирования (пустой указатель) — std::logic_error,
    // перехватывается самым общим обработчиком std::exception.
    Inventory pocket("Pocket");
    try
    {
        pocket.Add(nullptr);
    }
    catch (const combat::CombatError& error)
    {
        std::cout << "caught CombatError: " << error.what() << "\n";
    }
    catch (const std::exception& error)               // самый общий — последним
    {
        std::cout << "caught std::exception: " << error.what() << "\n";
    }

    std::cout << "\n=== Program finished ===\n";
}

} // namespace combat
