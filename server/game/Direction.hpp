#pragma once

#include <string>
#include <tbaricault/math.hpp>


class Direction final
{
    public :
        enum class Value
        {
            North = 1,
            East = 2,
            South = 3,
            West = 4,
        };

        static constexpr int Min = static_cast<int>(Value::North);
        static constexpr int Max = static_cast<int>(Value::West);

        Value mValue;

        static Direction Random() noexcept;

        Direction(const Direction &aOther) noexcept = default;
        Direction(Direction &&aOther) noexcept = default;
        Direction(Value aValue = Value::North) noexcept;
        Direction(int aValue);
        Direction(const std::string &aValue);

        ~Direction() noexcept = default;

        Direction &operator=(const Direction &aOther) noexcept = default;
        Direction &operator=(Direction &&aOther) noexcept = default;

        bool operator==(const Direction &aOther) const noexcept;

        operator Value() const noexcept;
        operator int() const noexcept;
        operator std::string() const;
        Direction Left() const noexcept;
        Direction Right() const noexcept;
        Direction Opposite() const noexcept;
        tbaricault::math::Vector2<int> Vector() const noexcept;
};
