#include <algorithm>
#include <functional>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include "armor.hpp"
#include "attack_style.hpp"
#include "battle.hpp"
#include "consumable.hpp"
#include "effect.hpp"
#include "errors.hpp"
#include "fighter.hpp"
#include "inventory.hpp"
#include "suite.hpp"
#include "weapon.hpp"

namespace combat
{
namespace
{

// Выполнить действие игрока и показать отказ, если нарушено правило.
// Нарушение правил боя — исключение CombatError; неверный запрос (например,
// надеть зелье) — std::invalid_argument. В обоих случаях ресурсы не меняются.
void Attempt(const std::string& title, const std::function<void()>& action)
{
    std::cout << "> " << title << '\n';
    try
    {
        action();
    }
    catch (const CombatError& error)
    {
        std::cout << "  REFUSED: " << error.what() << '\n';
    }
    catch (const std::invalid_argument& error)
    {
        std::cout << "  REJECTED: " << error.what() << '\n';
    }
}

// Проверка правил после каждого раунда:
//   1) поверженный боец не имеет очков действия;
//   2) здоровье и мана в пределах от нуля до максимума;
//   6) очки действия не отрицательны.
bool RulesHold(const std::vector<const Fighter*>& fighters)
{
    return std::ranges::all_of(fighters, [](const Fighter* fighter)
                               {
                                   return fighter->GetHealth() >= 0 && fighter->GetHealth() <= fighter->GetMaxHealth()
                                          && fighter->GetMana() >= 0 && fighter->GetMana() <= fighter->GetMaxMana()
                                          && fighter->GetActionPoints() >= 0
                                          && (!fighter->IsDefeated() || fighter->GetActionPoints() == 0);
                               });
}

void CheckRules(const std::vector<const Fighter*>& fighters)
{
    std::cout << "Rules 1, 2, 6 after the round: "
              << (RulesHold(fighters) ? "hold for every fighter" : "BROKEN") << '\n';
}

std::unique_ptr<BaseItem> WeaponItem(std::string_view name, std::int32_t bonus)
{
    return std::make_unique<Weapon>(name, bonus, std::make_shared<Effect>("None", 0));
}

std::unique_ptr<BaseItem> ArmorItem(std::string_view name, std::int32_t bonus)
{
    return std::make_unique<Armor>(name, bonus, std::make_shared<Effect>("None", 0));
}

std::unique_ptr<BaseItem> Potion(std::string_view name, std::int32_t heal)
{
    return std::make_unique<Consumable>(name, heal, std::make_shared<Effect>("None", 0));
}

// Варианты использования «Снарядить свиту» и «Вести инвентарь»:
// предметы разных классов в одном инвентаре, поиск, экипировка и отказы.
void PrepareSuite(Suite& suite, Fighter& knight, Fighter& mage, Fighter& rogue)
{
    // Свита владеет одним инвентарём. Предметы разных классов лежат в одном контейнере.
    Inventory& inventory = suite.GetInventory();
    inventory.Add(WeaponItem("Iron Sword", 4));
    inventory.Add(WeaponItem("Oak Staff", 2));
    inventory.Add(ArmorItem("Iron Armor", 2));
    inventory.Add(ArmorItem("Leather Armor", 1));
    inventory.Add(Potion("Health Potion", 30));
    inventory.Add(Potion("Health Potion", 30));
    inventory.Add(std::make_unique<Weapon>());               // Wooden Sword
    inventory.Add(std::make_unique<Armor>());                // Cloth Shirt

    // Правило: в инвентаре не больше MAX_CAPACITY предметов.
    std::cout << "Inventory is full: " << std::boolalpha << inventory.IsFull() << '\n';
    Attempt("add a ninth item to the full inventory", [&] { inventory.Add(Potion("Ninth Potion", 10)); });
    std::cout << "Items in the inventory after the refusal: " << inventory.GetSize() << "\n\n";

    inventory.SortByName();
    inventory.PrintContents();

    // Поиск: по названию, по инвентарному номеру и по подстроке.
    std::cout << "Find(\"Oak Staff\"): " << *inventory.Find("Oak Staff") << '\n';
    std::cout << "Find(2): " << *inventory.Find(2) << '\n';
    std::cout << "FindByName(\"Potion\"): " << inventory.FindByName("Potion").size() << " item(s)\n";
    std::cout << "Find(\"No such item\"): " << inventory.Find("No such item") << "\n\n";

    // Снаряжение: оружие и броня надеваются ровно на одного бойца, в слоте — один предмет.
    knight.Equip(*inventory.Find("Iron Sword"));
    knight.Equip(*inventory.Find("Iron Armor"));
    mage.Equip(*inventory.Find("Oak Staff"));
    rogue.Equip(*inventory.Find("Leather Armor"));
    std::cout << '\n';
    Attempt("equip a second weapon (Wooden Sword) on the knight", [&] { knight.Equip(*inventory.Find("Wooden Sword")); });
    Attempt("equip a potion", [&] { knight.Equip(*inventory.Find("Health Potion")); });

    // Инвентарь: выбросить ненужное.
    std::cout << "\nRemoved useless items: " << inventory.RemoveIf([](const BaseItem& item)
                                                                   { return item.GetName() == "Wooden Sword"; }) << '\n';
    inventory.PrintContents();
    suite.InspectSuite();
}

// Сценарии 1–3 задания 2: ход союзного бойца, отказ в действии, расходник; победа свиты.
void WinBattle()
{
    const auto knight = std::make_shared<Fighter>(1, 80, 10, 12, 5, "Earthquake", 15, 12);
    const auto mage = std::make_shared<Fighter>(2, 50, 20, 6, 2, "Frost Bolt", 8, 9,
                                                std::make_shared<Effect>("Weaken", 2, -4));
    const auto rogue = std::make_shared<Fighter>(3, 60, 15, 9, 3, "Backstab", 6, 7);
    auto brute = std::make_shared<Fighter>(4, 45, 0, 14, 2, "Roar", 10, 6);
    auto boss = std::make_shared<Fighter>(5, 60, 0, 8, 4, "Smash", 10, 6);

    Suite suite("Allies");
    suite.AddFighter(knight);
    suite.AddFighter(mage);
    suite.AddFighter(rogue);

    std::cout << "===== 1. Use cases \"Equip the suite\" and \"Keep the inventory\" =====\n";
    PrepareSuite(suite, *knight, *mage, *rogue);

    std::cout << "\n===== 2. Use case \"Fight a battle\": the suite wins =====\n";
    // Динамическое конфигурирование: у предводителя противников двойной удар.
    boss->SetAttackStyle(std::make_unique<CriticalAttack>());

    const std::vector<const Fighter*> everyone{ knight.get(), mage.get(), rogue.get(), brute.get(), boss.get() };
    Battle battle("Duel", suite, { brute, boss });
    battle.PrintStatus();

    for (int round = 1; round <= 10 && !battle.IsOver(); ++round)
    {
        battle.StartRound();

        if (round == 1)
        {
            battle.Attack(*rogue, *boss);

            // Сценарий 2: отказ в выполнении действия — маны меньше стоимости заклинания.
            // Мана и очко действия остаются неизрасходованными.
            std::cout << "  knight before the attempt: mana " << knight->GetMana()
                      << ", AP " << knight->GetActionPoints() << '\n';
            Attempt("the knight casts Earthquake (cost 15, mana 10)", [&] { battle.CastSpell(*knight, *brute); });
            std::cout << "  knight after the attempt:  mana " << knight->GetMana()
                      << ", AP " << knight->GetActionPoints() << '\n';

            // Сценарий 1, шаги 2–6: базовая атака и заклинание с отрицательным эффектом.
            battle.Attack(*knight, *brute);
            battle.CastSpell(*mage, *boss);
        }
        else if (round == 2)
        {
            Attempt("use an item that is not in the inventory", [&] { battle.UseItem("Elixir", *mage); });

            // Сценарий 3: расходник — здоровье восстанавливается не выше максимума,
            // из инвентаря изымается ровно один экземпляр.
            std::cout << "  potions before: " << suite.GetInventory().FindByName("Potion").size() << '\n';
            battle.UseItem("Health Potion", *mage);
            std::cout << "  potions after:  " << suite.GetInventory().FindByName("Potion").size() << '\n';

            battle.Attack(*knight, *boss);
            battle.Attack(*rogue, *boss);
        }
        else if (round == 3)
        {
            battle.Attack(*knight, *boss);
            battle.Attack(*mage, *boss);
            battle.Attack(*rogue, *boss);
        }
        else if (round == 4)
        {
            battle.Attack(*knight, *boss);

            // Цель повержена: действие отклоняется, очко действия не тратится.
            std::cout << "  rogue AP before the attempt: " << rogue->GetActionPoints() << '\n';
            Attempt("the rogue attacks the defeated boss", [&] { battle.Attack(*rogue, *boss); });
            std::cout << "  rogue AP after the attempt:  " << rogue->GetActionPoints() << '\n';

            battle.Attack(*rogue, *brute);
            battle.UseItem("Health Potion", *mage);
        }
        else
        {
            battle.Attack(*knight, *brute);
            battle.Attack(*mage, *brute);
            battle.Attack(*rogue, *brute);
        }

        // Правило 6: у бойца не осталось очков действия.
        Attempt("the knight acts a second time in the same round", [&] { battle.Attack(*knight, *brute); });

        // Ход переходит к противникам.
        battle.PassTurn();
        CheckRules(everyone);
    }

    std::cout << "\nBattle is over after " << battle.GetRound() << " round(s). Winner: "
              << (battle.Winner() == Side::Allies ? "the suite" : "the enemies") << '\n';
    suite.GetInventory().PrintContents();
}

// Тот же цикл боя, но свита гибнет: исход боя — поражение.
void LoseBattle()
{
    std::cout << "\n===== 3. The same cycle, another outcome: the suite loses =====\n";

    const auto loner = std::make_shared<Fighter>(1, 20, 0, 5, 0, "Kick", 5, 3);
    auto wolf1 = std::make_shared<Fighter>(2, 30, 0, 10, 0, "Bite", 5, 4);
    auto wolf2 = std::make_shared<Fighter>(3, 30, 0, 10, 0, "Bite", 5, 4);

    Suite suite("Loner");
    suite.AddFighter(loner);
    Battle battle("Ambush", suite, { wolf1, wolf2 });

    battle.StartRound();
    battle.Attack(*loner, *wolf1);
    battle.PassTurn();

    std::cout << "\nBattle is over: " << std::boolalpha << battle.IsOver()
              << ". Winner: " << (battle.Winner() == Side::Enemies ? "the enemies" : "the suite") << '\n';
    suite.InspectSuite();

    // Правило 1: поверженный боец не получает очков действия и не действует.
    std::cout << "A defeated fighter is granted an action point: " << loner->GrantActionPoints(1) << '\n';
    try
    {
        battle.StartRound();
    }
    catch (const std::logic_error& error)
    {
        std::cout << "A finished battle cannot go on: " << error.what() << '\n';
    }
}

} // namespace

// Демонстрация курсового проекта: ядро пошаговой боевой системы.
void RunCourseDemo()
{
    WinBattle();
    LoseBattle();
}

} // namespace combat
