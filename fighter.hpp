#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "effect.hpp"
#include "spell.hpp"

namespace combat
{

class BaseItem;
class IAttackStyle;

// Боец: участник боя (союзник или противник) с характеристиками и состоянием.
// Сам следит за своими ресурсами и не даёт нарушить правила:
//   1) поверженный боец (здоровье = 0) не действует и не получает очков действия;
//   2) здоровье и мана не отрицательны и не выше максимума;
//   6) за раунд тратится не больше очков действия, чем начислено.
class Fighter
{
private:
    std::int32_t m_id;
    std::int32_t m_health;
    std::int32_t m_maxHealth;
    std::int32_t m_mana;
    std::int32_t m_maxMana;
    std::int32_t m_actionPoints;
    std::int32_t m_attack;
    std::int32_t m_defense;

    // Композиция: заклинание принадлежит бойцу и живёт ровно столько же.
    Spell m_spell;

    // Объект поведения: стиль атаки. Боец хранит его в unique_ptr на интерфейс
    // и не знает, какая реализация подставлена, — поведение меняется подменой объекта.
    std::unique_ptr<IAttackStyle> m_attackStyle;

    // Эффекты, наложенные на бойца (заклинаниями). Боец знает свои эффекты,
    // эффект не знает, на ком лежит.
    std::vector<Effect> m_effects;

    // Слоты экипировки (правило 3: в слоте ровно один предмет).
    // Предмет остаётся в инвентаре свиты, боец хранит на него только ссылку.
    const BaseItem* m_weapon = nullptr;
    const BaseItem* m_armor = nullptr;

public:
    Fighter(std::int32_t id, std::int32_t health, std::int32_t mana,
            std::int32_t attack, std::int32_t defense,
            std::string_view spellName, std::int32_t spellCost, std::int32_t spellDamage,
            std::shared_ptr<Effect> spellEffect = nullptr);

    Fighter() = delete;
    Fighter(const Fighter&) = delete;
    Fighter(Fighter&&) = delete;
    Fighter& operator=(const Fighter&) = delete;
    Fighter& operator=(Fighter&&) = delete;

    ~Fighter() = default;

    // Динамическое конфигурирование: подмена объекта поведения во время работы.
    void SetAttackStyle(std::unique_ptr<IAttackStyle> style);

    [[nodiscard]] std::int32_t GetId() const;
    [[nodiscard]] std::int32_t GetHealth() const;
    [[nodiscard]] std::int32_t GetMaxHealth() const;
    [[nodiscard]] std::int32_t GetMana() const;
    [[nodiscard]] std::int32_t GetMaxMana() const;
    [[nodiscard]] std::int32_t GetActionPoints() const;

    // Атака с учётом наложенных эффектов: базовая атака плюс модификаторы эффектов,
    // но не меньше нуля.
    [[nodiscard]] std::int32_t GetAttack() const;
    [[nodiscard]] std::int32_t GetDefense() const;
    [[nodiscard]] const Spell& GetSpell() const;
    [[nodiscard]] const std::vector<Effect>& GetEffects() const;

    // Правило 1: боец повержен, когда здоровье равно нулю.
    [[nodiscard]] bool IsDefeated() const;

    // Начало раунда: длительность эффектов уменьшается на один раунд,
    // закончившиеся эффекты снимаются.
    void BeginRound();

    // Начисление очков действия на раунд. Поверженному бойцу очки не начисляются.
    // Возвращает, начислено ли очко (false — боец повержен).
    bool GrantActionPoints(std::int32_t amount);

    // Включаемый шаг любого действия: списать одно очко действия.
    // Правило 6: если очков нет — NoActionPointsError, действие отклоняется.
    void SpendActionPoint();

    // Базовая атака: урон считает объект поведения, защита цели уменьшает урон до минимума в 1.
    void Attack(Fighter& target);

    // Получение урона. Здоровье не становится меньше нуля;
    // при нуле боец повержен и теряет очки действия.
    void TakeDamage(std::int32_t amount);

    // Заклинание на цель: проверка маны, расход маны, урон, эффект.
    void CastSpell(Fighter& target);

    // Наложить на бойца копию эффекта (на срок его длительности).
    void ApplyEffect(const Effect& effect);

    // Восстановление ресурсов предметами: не выше максимума.
    void RestoreHealth(std::int32_t amount);
    void RestoreMana(std::int32_t amount);

    // Применение к бойцу оружия и брони: предмет повышает параметр, а не снижает.
    void IncreaseAttack(std::int32_t bonus);
    void IncreaseDefense(std::int32_t bonus);

    // Надеть предмет из инвентаря в слот оружия или брони.
    // Правило 3: слот уже занят — SlotOccupiedError; предмет не надевается — std::invalid_argument.
    void Equip(const BaseItem& item);

    // Состояние бойца одной строкой.
    [[nodiscard]] std::string Describe() const;
};

} // namespace combat
