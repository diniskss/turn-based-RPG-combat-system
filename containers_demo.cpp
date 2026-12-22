#include <algorithm>
#include <cstdint>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <memory>
#include <ranges>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "armor.hpp"
#include "attack_style.hpp"
#include "base_item.hpp"
#include "consumable.hpp"
#include "demos.hpp"
#include "effect.hpp"
#include "fighter.hpp"
#include "gold.hpp"
#include "i_equipable.hpp"
#include "inventory.hpp"
#include "loot.hpp"
#include "reward_rule.hpp"
#include "rewards.hpp"
#include "weapon.hpp"

namespace
{

void PrintHeader(std::string_view title)
{
    std::cout << "\n=== " << title << " ===\n";
}

} // namespace

namespace combat
{

// Демонстрация ЛР 7: контейнеры STL, алгоритмы, std::variant и лямбда-функции.
// В демонстрации нет ни одного ручного цикла: по контейнерам работают только алгоритмы.
void RunContainersDemo()
{
    using combat::Armor;
    using combat::BaseItem;
    using combat::Consumable;
    using combat::Effect;
    using combat::Fighter;
    using combat::Gold;
    using combat::Inventory;
    using combat::Weapon;

    std::cout << std::boolalpha;   // печатать true и false, а не 1 и 0

    // ---------- 1. Контейнеры ----------
    // У каждого контейнера своя работа: vector — предметы по номеру, array — таблица постоянного размера,
    // list — очередь с удалением из середины, map — справочник «номер бойца → награда», span — «окно» на чужие элементы.
    PrintHeader("1. Containers: vector, array, list, map, span");

    // std::vector<std::unique_ptr<BaseItem>>: в инвентаре лежат объекты разных классов иерархии,
    // и все они проходят через указатель на базовый класс. Инвентарь владеет предметами.
    Inventory stash("Stash");
    stash.Add(std::make_unique<Weapon>("Ice Axe", 12, std::make_shared<Effect>("Freeze", 2)));
    stash.Add(std::make_unique<Armor>("Knight Armor", 12, std::make_shared<Effect>("Protection", 5)));
    stash.Add(std::make_unique<Consumable>("Health Potion", 40, std::make_shared<Effect>("Regeneration", 1)));
    stash.Add(std::make_unique<Weapon>("Wooden Sword", 1, std::make_shared<Effect>("None", 0)));
    stash.Add(std::make_unique<Weapon>("Fire Sword", 15, std::make_shared<Effect>("Bleeding", 3)));
    stash.PrintContents();

    // std::array<Gold, 3>: награда за победу по рангу противника. Три значения, всегда три.
    std::cout << "array, reward by rank: ";
    std::ranges::copy(REWARD_BY_RANK, std::ostream_iterator<Gold>(std::cout, "; "));
    std::cout << "\n";
    std::cout << "reward for an elite opponent: " << RewardFor(Rank::eElite) << "\n";

    // std::list<std::int32_t>: очередь ходов — номера бойцов. Новый боец встаёт в конец,
    // а выходит из середины: у списка вставка и удаление в найденной позиции быстрые.
    std::list<std::int32_t> turnOrder{ 1, 2, 3 };
    turnOrder.push_front(5);    // герой действует первым
    turnOrder.push_back(4);     // опоздавший — в конец
    std::cout << "list, turn order: ";
    std::ranges::copy(turnOrder, std::ostream_iterator<std::int32_t>(std::cout, "; "));
    std::cout << "\n";

    // std::map<std::int32_t, Gold>: награда за победу по номеру противника.
    // Пары «ключ — значение», обход идёт по порядку ключей.
    std::map<std::int32_t, Gold> bounties{ { 3, Gold{ 60 } }, { 1, Gold{ 10 } } };
    bounties.insert_or_assign(2, Gold{ 25 });   // нет ключа — создаётся, есть — заменяется
    std::cout << "map, bounties: ";
    std::ranges::for_each(bounties, [](const auto& pair)
    {
        std::cout << "#" << pair.first << " -> " << pair.second << "; ";
    });
    std::cout << "\n";

    // std::span: одна функция Total для разных контейнеров — вектора, массива и их части.
    std::vector<Gold> fines{ Gold{ 15 }, Gold{ 40 }, Gold{ 5 } };
    std::cout << "span: Total(vector) = " << Total(fines)
              << ", Total(array) = " << Total(REWARD_BY_RANK)
              << ", Total(first two of the vector) = " << Total(std::span{ fines }.first(2)) << "\n";

    // ---------- 2. Алгоритмы: сортировка и поиск ----------
    // Алгоритм ничего не знает о контейнере: он работает с диапазоном через итераторы.
    // Условия поиска и правила сравнения передаются лямбда-функциями.
    PrintHeader("2. Algorithms: sort, find, find_if, min_element, max_element");

    // sort: инвентарь по названию. Внутри SortByName — std::ranges::sort с проекцией на название.
    stash.SortByName();
    stash.PrintContents();

    // sort без правила сравнения берёт operator< элементов — у Gold это operator<=> из ЛР 6.
    std::ranges::sort(fines);
    std::cout << "sort(fines) by operator<=>: ";
    std::ranges::copy(fines, std::ostream_iterator<Gold>(std::cout, "; "));
    std::cout << "\n";

    // У списка свой метод sort: std::sort требует доступа по номеру, а у списка его нет.
    turnOrder.sort();
    std::cout << "turnOrder.sort(): ";
    std::ranges::copy(turnOrder, std::ostream_iterator<std::int32_t>(std::cout, "; "));
    std::cout << "\n";

    // find: боец 2 вышел из очереди. find ищет элемент, равный заданному, и возвращает его позицию.
    const auto position = std::ranges::find(turnOrder, 2);
    if (position != turnOrder.end())
    {
        turnOrder.erase(position);
    }
    std::cout << "find(2) + erase: ";
    std::ranges::copy(turnOrder, std::ostream_iterator<std::int32_t>(std::cout, "; "));
    std::cout << "\n";

    // Внутри Inventory::Find те же алгоритмы: find_if с лямбдой и find с проекцией на номер предмета.
    const BaseItem* byName = stash.Find("Ice Axe");
    const BaseItem* byNumber = stash.Find(2);
    std::cout << "Find(\"Ice Axe\") by find_if:          " << *byName << "\n";
    std::cout << "Find(2) by find with a projection: " << *byNumber << "\n";

    // find_if: первая награда не меньше 20 gold. Условие поиска — лямбда.
    const auto firstBig = std::ranges::find_if(fines, [](const Gold& fine) { return fine >= Gold{ 20 }; });
    std::cout << "find_if(fine >= 20 gold): ";
    if (firstBig != fines.end())
    {
        std::cout << *firstBig << "\n";
    }
    else
    {
        std::cout << "not found\n";
    }

    // min_element и max_element: самая маленькая и самая большая награда.
    std::cout << "min_element(fines): " << *std::ranges::min_element(fines) << "\n";
    std::cout << "max_element(fines): " << *std::ranges::max_element(fines) << "\n";

    // max_element по словарю: самый ценный противник. Проекция говорит, что сравнивать нужно значение пары.
    const auto mostValuable = std::ranges::max_element(bounties, {}, [](const auto& pair) { return pair.second; });
    std::cout << "max_element(bounties): fighter #" << mostValuable->first
              << ", bounty " << mostValuable->second << "\n";
    // Проверить ключ, не создавая элемент: operator[] на месте contains создал бы пустой.
    std::cout << "bounties contains fighter 4: " << bounties.contains(4) << "\n";

    // ---------- 3. Алгоритмы: копирование, преобразование и представления ----------
    PrintHeader("3. Algorithms: copy, copy_if, transform; views::filter, views::transform");

    // copy: подборка предметов без передачи владения. unique_ptr не копируется,
    // поэтому копируются обычные указатели: представление превращает unique_ptr в результат get().
    const std::vector<const BaseItem*> items = stash.Items();
    std::cout << "copy: " << items.size() << " non-owning pointers to the items of the stash\n";

    // copy_if: в новую подборку попадают только те предметы, которые можно экипировать.
    // Условие фильтра — лямбда: предмет реализует интерфейс IEquipable.
    std::vector<const BaseItem*> equipable;
    std::ranges::copy_if(items, std::back_inserter(equipable), [](const BaseItem* item)
    {
        return dynamic_cast<const IEquipable*>(item) != nullptr;
    });
    std::cout << "copy_if: " << equipable.size() << " equipable of " << items.size() << ":\n";
    std::ranges::for_each(equipable, [](const BaseItem* item) { std::cout << "  - " << *item << "\n"; });

    // transform: из сумм — их удвоенные копии. Создаётся новый вектор.
    std::vector<Gold> doubled;
    std::ranges::transform(fines, std::back_inserter(doubled), [](const Gold& fine) { return fine * 2; });
    std::cout << "transform(fines * 2): ";
    std::ranges::copy(doubled, std::ostream_iterator<Gold>(std::cout, "; "));
    std::cout << "\n";

    // views::filter и views::transform — представление: фильтрует и преобразует на лету, ничего не копируя.
    // Строка с | ничего не вычисляет: названия добываются, только когда представление обходят.
    const auto isWeapon = [](const BaseItem* item) { return dynamic_cast<const Weapon*>(item) != nullptr; };
    const auto nameOf = [](const BaseItem* item) { return item->GetName(); };
    auto weaponNames = items | std::views::filter(isWeapon) | std::views::transform(nameOf);
    std::cout << "items | views::filter(isWeapon) | views::transform(nameOf): ";
    std::ranges::copy(weaponNames, std::ostream_iterator<std::string_view>(std::cout, "; "));
    std::cout << "\n";

    // То же представление внутри Inventory::FindByName: описания предметов, в названии которых есть "Sword".
    std::cout << "stash.FindByName(\"Sword\"):\n";
    std::ranges::for_each(stash.FindByName("Sword"), [](const std::string& description)
    {
        std::cout << "  - " << description << "\n";
    });

    // ---------- 4. Алгоритмы: удаление ----------
    PrintHeader("4. Algorithms: remove_if + erase, erase_if, erase");

    // Подборки items и equipable больше не используются: инвентарь сейчас изменится,
    // и указатели на удалённые предметы стали бы недействительными.
    // remove_if ничего не удаляет: он передвигает оставшиеся элементы в начало и возвращает границу.
    // Удаляет хвост метод erase контейнера — вместе с предметами, которыми владел инвентарь.
    const auto expired = stash.RemoveWithoutEffect();
    std::cout << "remove_if + erase: removed " << expired << " item(s) without effect\n";
    stash.PrintContents();

    // erase_if (C++20) — то же одной функцией. Условие удаления — лямбда.
    const auto potions = stash.RemoveIf([](const BaseItem& item) { return item.GetName().starts_with("Health"); });
    std::cout << "erase_if: removed " << potions << " item(s) with a name starting with 'Health'\n";
    stash.PrintContents();

    // remove без предиката: сдвигает в начало элементы, не равные заданному (сравнение через operator==),
    // и возвращает границу; хвост удаляет erase.
    const auto gone = std::ranges::remove(fines, Gold{ 15 });
    fines.erase(gone.begin(), gone.end());
    std::cout << "remove(fines, 15 gold) + erase: ";
    std::ranges::copy(fines, std::ostream_iterator<Gold>(std::cout, "; "));
    std::cout << "\n";

    // std::erase для списка — аналог remove + erase: удалить все вхождения значения.
    std::erase(turnOrder, 3);
    std::cout << "std::erase(turnOrder, 3): ";
    std::ranges::copy(turnOrder, std::ostream_iterator<std::int32_t>(std::cout, "; "));
    std::cout << "\n";

    // ---------- 5. std::variant и std::visit ----------
    PrintHeader("5. std::variant Loot and std::visit");

    // Добыча бывает ровно одного из трёх видов, у каждого свои данные.
    const std::vector<Loot> drops{ Gold{ 25 }, Experience{ 40 }, ItemDrop{ "Fire Sword" }, Gold{ 60 } };
    std::cout << "loot: ";
    std::ranges::copy(drops, std::ostream_iterator<Loot>(std::cout, "; "));
    std::cout << "\n";

    // std::visit вызывает ту лямбду, параметр которой совпадает с типом хранимого значения.
    // Overloaded собирает три лямбды в один объект-посетитель. Лямбды захватывают переменные по ссылке.
    Gold lootGold{ 0 };
    std::int32_t lootExperience = 0;
    std::vector<std::string> droppedItems;
    const auto collect = Overloaded{
        [&lootGold](const Gold& gold) { lootGold += gold; },
        [&lootExperience](const Experience& experience) { lootExperience += experience.points; },
        [&droppedItems](const ItemDrop& item) { droppedItems.push_back(item.name); },
    };
    std::ranges::for_each(drops, [&collect](const Loot& loot) { std::visit(collect, loot); });
    std::cout << "after std::visit: " << lootGold << ", " << lootExperience << " XP"
              << ", items dropped: " << droppedItems.size();
    if (!droppedItems.empty())
    {
        std::cout << " ('" << droppedItems.front() << "')";
    }
    std::cout << "\n";
    // collect объявлен позже переменных и уничтожается раньше них: ни одна ссылка не повисла.

    // ---------- 6. Захват переменных ----------
    PrintHeader("6. Capture: [value], [&reference], [this]");

    // Инвентарь изменился в разделе 4, поэтому подборка указателей создаётся заново.
    const std::vector<const BaseItem*> left = stash.Items();
    std::int32_t threshold = 2;
    // [threshold] — копия на момент создания лямбды.
    const auto byValue = [threshold](const BaseItem* item) { return item->GetEffect().GetDuration() > threshold; };
    // [&threshold] — ссылка: лямбда видит текущее значение переменной.
    const auto byReference = [&threshold](const BaseItem* item) { return item->GetEffect().GetDuration() > threshold; };
    threshold = 4;
    std::cout << "threshold was 2 when the lambdas were created, now it is " << threshold << "\n";
    std::cout << "count_if with [threshold]:  " << std::ranges::count_if(left, byValue) << " (compares with 2)\n";
    std::cout << "count_if with [&threshold]: " << std::ranges::count_if(left, byReference) << " (compares with 4)\n";
    // Обе лямбды применены здесь же: лямбда со ссылкой не должна пережить переменную threshold.

    // [this]: в методе класса лямбде нужно поле этого объекта — m_longEffectRounds.
    // Захватывается указатель на объект, а не его копия. Внутри HasLongEffect — алгоритм any_of.
    std::cout << "stash: any_of with [this], effect longer than " << stash.GetLongEffectRounds()
              << " rounds: " << stash.HasLongEffect() << "\n";
    Inventory strict("Strict", 6);
    strict.Add(std::make_unique<Armor>("Knight Armor", 12, std::make_shared<Effect>("Protection", 5)));
    std::cout << "strict: any_of with [this], effect longer than " << strict.GetLongEffectRounds()
              << " rounds: " << strict.HasLongEffect() << "\n";

    // ---------- 7. std::function в поле ----------
    PrintHeader("7. std::function in a field: RewardCalculator");

    Fighter loser(2, 80, 30, 1, "Ice Lance", 40, 8, 3);
    // Объект поведения из ЛР 5: стиль атаки — класс-наследник IAttackStyle со своими методами.
    loser.SetAttackStyle(std::make_unique<CriticalAttack>());
    std::cout << "behavior object (LR 5): attack style '" << loser.AttackStyleName() << "'\n";

    // std::function: правило награды — одна функция, она задаётся лямбдой при создании.
    // Награда за победу — удвоенная атака побеждённого.
    RewardCalculator rewards([](const Fighter& defeated) { return Gold{ defeated.GetAttack() * 2 }; });
    std::cout << "rule 'twice the attack':       " << rewards.RewardFor(loser) << "\n";

    // Поведение заменяется другой лямбдой — по выводу видна смена поведения.
    // Эта лямбда захватывает константу minimum по значению.
    const Gold minimum{ 30 };
    rewards.SetRule([minimum](const Fighter& defeated) { return std::max(Gold{ defeated.GetAttack() }, minimum); });
    std::cout << "rule 'not less than 30 gold': " << rewards.RewardFor(loser) << "\n";

    // ---------- 8. Обобщённая лямбда ----------
    PrintHeader("8. Generic lambda: auto parameter and <typename T>");

    // Параметр auto делает лямбду шаблоном: её operator() создаётся заново для каждого типа аргумента,
    // как функция-шаблон из ЛР 6. Одна и та же лямбда печатает контейнеры разных типов.
    const auto printAll = [](std::string_view title, const auto& container)
    {
        std::cout << title;
        std::ranges::for_each(container, [](const auto& element) { std::cout << element << "; "; });
        std::cout << "\n";
    };
    printAll("vector<Gold>:   ", fines);
    printAll("array<Gold, 3>: ", REWARD_BY_RANK);
    printAll("list<int32_t>:  ", turnOrder);
    printAll("vector<Loot>:   ", drops);

    // В C++20 параметр шаблона можно назвать явно — например, чтобы потребовать, чтобы аргумент был вектором.
    const auto printVector = []<typename T>(std::string_view title, const std::vector<T>& values)
    {
        std::cout << title;
        std::ranges::for_each(values, [](const auto& element) { std::cout << element << "; "; });
        std::cout << "\n";
    };
    printVector("vector<Gold> by <typename T>: ", doubled);
    // printVector("not a vector: ", REWARD_BY_RANK);   // не скомпилируется: аргумент — std::array, а не std::vector

    // Обобщённая лямбда в std::visit: все варианты обрабатывает одна функция,
    // а различает их if constexpr — «есть ли у этого типа метод GetAmount()».
    Gold paid{ 0 };
    std::ranges::for_each(drops, [&paid](const Loot& loot)
    {
        std::visit([&paid](const auto& concrete)
        {
            if constexpr (requires { concrete.GetAmount(); })
            {
                paid += concrete;   // сумма есть только у золота
            }
        }, loot);
    });
    std::cout << "gold in the loot, counted by one generic lambda: " << paid << "\n";

    std::cout << "\n=== Program finished ===\n";
}

} // namespace combat
