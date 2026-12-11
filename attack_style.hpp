#pragma once

#include <cstdint>
#include <memory>
#include <string_view>

namespace combat
{

class Fighter;

// Интерфейс объекта поведения: стиль атаки бойца.
// Боец не решает сам, сколько урона наносить, — поручает это объекту поведения.
// Подставили другой объект — изменилось поведение (конфигурирование).
class IAttackStyle
{
public:
    virtual ~IAttackStyle() noexcept = default;

    // Урон, который боец attacker наносит своим базовым ударом.
    [[nodiscard]] virtual std::int32_t Damage(const Fighter& attacker) const = 0;

    // Название стиля: по выводу программы видно, какой стиль активен.
    [[nodiscard]] virtual std::string_view Name() const = 0;
};

// Реализация 1: обычная атака, урон равен атаке бойца.
class NormalAttack final : public IAttackStyle
{
public:
    [[nodiscard]] std::int32_t Damage(const Fighter& attacker) const override;
    [[nodiscard]] std::string_view Name() const override;
};

// Реализация 2: критическая атака, двойной урон.
class CriticalAttack final : public IAttackStyle
{
public:
    [[nodiscard]] std::int32_t Damage(const Fighter& attacker) const override;
    [[nodiscard]] std::string_view Name() const override;
};

} // namespace combat
