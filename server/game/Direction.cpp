#include <stdexcept>
#include <tbaricault/uniconvert.hpp>

#include "Direction.hpp"
#include "Random.hpp"


int Direction::Min() noexcept
{
    return static_cast<int>(Value::North);
}

int Direction::Max() noexcept
{
    return static_cast<int>(Value::West);
}

Direction Direction::Random() noexcept
{
    return Direction(Random::Instance().RandInt(
        Direction::Min(),
        Direction::Max()
    ));
}


Direction::Direction(Value aValue) noexcept
    : mValue(aValue)
{
    return;
}

Direction::Direction(int aValue)
{
    if (aValue < static_cast<int>(Value::North) || aValue > static_cast<int>(Value::West))
        throw std::runtime_error("invalid direction value");
    this->mValue = static_cast<Value>(aValue);
    return;
}

Direction::Direction(const std::string &aValue)
    : Direction(tbaricault::uniconvert::convert<std::string, int>(aValue))
{
    return;
}


bool Direction::operator==(const Direction &aOther) const noexcept
{
    return this->mValue == aOther.mValue;
}

Direction::operator Direction::Value() const noexcept
{
    return this->mValue;
}

Direction::operator int() const noexcept
{
    return static_cast<int>(this->mValue);
}

Direction::operator std::string() const
{
    return tbaricault::uniconvert::convert<int, std::string>(*this);
}

Direction Direction::Left() const noexcept
{
    switch (this->mValue)
    {
        case Value::North:
            return Value::West;
        case Value::East:
            return Value::North;
        case Value::South:
            return Value::East;
        case Value::West:
            return Value::South;
    }
    return Value::East;
}

Direction Direction::Right() const noexcept
{
    switch (this->mValue)
    {
        case Value::North:
            return Value::East;
        case Value::East:
            return Value::South;
        case Value::South:
            return Value::West;
        case Value::West:
            return Value::North;
    }
    return Value::East;
}

Direction Direction::Opposite() const noexcept
{
    switch (this->mValue)
    {
        case Value::North:
            return Value::South;
        case Value::East:
            return Value::West;
        case Value::South:
            return Value::North;
        case Value::West:
            return Value::East;
    }
    return Value::East;
}

tbaricault::math::Vector2<int> Direction::Vector() const noexcept
{
    switch (this->mValue)
    {
        case Value::North:
            return tbaricault::math::Vector2<int>::down();
        case Value::East:
            return tbaricault::math::Vector2<int>::right();
        case Value::South:
            return tbaricault::math::Vector2<int>::up();
        case Value::West:
            return tbaricault::math::Vector2<int>::left();
    }
    return 0;
}
