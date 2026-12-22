#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>

#include "effect.hpp"

namespace combat
{

// Заклинание: активный навык бойца, расходующий ману.
// Применяется бойцом к другому бойцу: наносит урон и может наложить эффект.
class Spell
{
private:
    std::string m_name;
    std::int32_t m_manaCost;
    std::int32_t m_damage;

    // Эффект необязателен (0..1): пустой указатель — заклинание наносит только урон.
    std::shared_ptr<Effect> m_effect;

public:
    Spell(std::string_view name, std::int32_t manaCost, std::int32_t damage,
          std::shared_ptr<Effect> effect = nullptr);

    Spell() = delete;
    Spell(const Spell&) = delete;
    Spell(Spell&&) = delete;
    Spell& operator=(const Spell&) = delete;
    Spell& operator=(Spell&&) = delete;

    ~Spell();

    [[nodiscard]] std::string_view GetName() const;
    [[nodiscard]] std::int32_t GetManaCost() const;
    [[nodiscard]] std::int32_t GetDamage() const;

    // Есть ли у заклинания эффект и какой.
    [[nodiscard]] bool HasEffect() const;
    [[nodiscard]] const Effect& GetEffect() const;

    // Сообщает о применении заклинания.
    void Use() const;
};

} // namespace combat
