#pragma once

#include <cstdint>
#include <iosfwd>

namespace combat
{

// Золото: денежная сумма в игре (цены, награды, кошелёк).
// Значимый класс: объект копируется целиком, а суммы складываются и сравниваются как числа.
class Gold
{
private:
    std::int32_t m_amount;

public:
    Gold() = delete;

    // explicit: число не превращается в золото само по себе.
    // Gold total = 10; не скомпилируется, а Gold total{ 10 }; — да.
    explicit Gold(std::int32_t amount);

    [[nodiscard]] std::int32_t GetAmount() const;

    // Составное присваивание — метод: меняет сам объект и возвращает ссылку на него.
    Gold& operator+=(Gold other);
    Gold& operator*=(std::int32_t times);

    // Бинарные операторы — свободные функции: они создают новый объект,
    // и оба операнда в них равноправны. Написаны прямо в классе со словом friend:
    // класс сам открывает им своё закрытое поле.
    friend Gold operator+(Gold left, Gold right)
    {
        return left += right;
    }

    // Цена, умноженная на количество. Вторая версия — чтобы работало и 3 * price.
    friend Gold operator*(Gold price, std::int32_t times)
    {
        return price *= times;
    }

    friend Gold operator*(std::int32_t times, Gold price)
    {
        return price * times;
    }

    // «Космический корабль» (C++20): компилятор сам сравнивает поле m_amount
    // и сразу даёт все шесть операторов: ==, !=, <, <=, >, >=.
    auto operator<=>(const Gold&) const = default;

    // Дружественная функция вывода: не метод (левый операнд у неё — поток),
    // но имеет доступ к закрытому полю. Определена в gold.cpp.
    friend std::ostream& operator<<(std::ostream& out, const Gold& gold);
};

} // namespace combat
