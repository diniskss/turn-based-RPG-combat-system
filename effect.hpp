#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace combat
{

// Эффект (бафф/дебафф): временное состояние, модифицирующее параметры бойца.
// В BaseItem хранится через std::shared_ptr: это вложенный объект,
// на котором видна разница между поверхностной и глубокой копией предмета.
//
// Правило нуля: поля std::string и std::int32_t сами умеют копироваться
// и освобождаться, поэтому ни одна из пяти специальных операций не написана.
class Effect
{
private:
    std::string m_name;
    std::int32_t m_duration;

    // Изменение атаки бойца на время действия: меньше нуля — дебафф, больше — бафф.
    std::int32_t m_attackModifier;

public:
    Effect(std::string_view name, std::int32_t duration, std::int32_t attackModifier = 0);

    Effect() = delete;

    [[nodiscard]] std::string_view GetName() const;
    [[nodiscard]] std::int32_t GetDuration() const;
    [[nodiscard]] std::int32_t GetAttackModifier() const;

    // Правило: длительность эффекта не бывает отрицательной
    void SetDuration(std::int32_t duration);

    // Два эффекта равны, если совпадают название, длительность и модификатор.
    [[nodiscard]] bool operator==(const Effect& other) const;

    [[nodiscard]] std::string Describe() const;
};

} // namespace combat
