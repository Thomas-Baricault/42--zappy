#pragma once

#include <string>
#include <tbaricault/math.hpp>


class Direction final
{
    public :
        enum class Value
        {
            East,
            North,
            South,
            West,
        };

        Value mValue;

        static Direction Random() noexcept;

        Direction() = delete;
        Direction(const Direction &aOther) noexcept = default;
        Direction(Direction &&aOther) noexcept = default;
        Direction(Value aValue) noexcept;
        Direction(int aIndex);

        ~Direction() noexcept = default;

        Direction &operator=(const Direction &aOther) noexcept = default;
        Direction &operator=(Direction &&aOther) noexcept = default;

        operator Value() const noexcept;
        operator std::string() const;
        Direction Left() const noexcept;
        Direction Right() const noexcept;
        Direction Opposite() const noexcept;
        tbaricault::math::Vector2<int> Vector() const noexcept;
};
