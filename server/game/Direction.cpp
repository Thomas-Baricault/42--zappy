#include <stdexcept>

#include "Direction.hpp"
#include "Random.hpp"


Direction Direction::Random() noexcept
{
    return Direction(Random::Instance().RandInt(0, 3));
}


Direction::Direction(Value aValue) noexcept
    : mValue(aValue)
{
    return;
}

Direction::Direction(int aIndex)
{
    switch (aIndex)
    {
        case 0:
        {
            this->mValue = Value::East;
            break;
        }
        case 1:
        {
            this->mValue = Value::North;
            break;
        }
        case 2:
        {
            this->mValue = Value::South;
            break;
        }
        case 3:
        {
            this->mValue = Value::West;
            break;
        }
        default:
            throw std::runtime_error("invalid direction index");
    }
}


Direction::operator Direction::Value() const noexcept
{
    return this->mValue;
}

Direction::operator std::string() const
{
    switch (this->mValue)
    {
        case Value::East:
            return "east";
        case Value::North:
            return "north";
        case Value::South:
            return "south";
        case Value::West:
            return "west";
    }
    return "";
}

Direction Direction::Left() const noexcept
{
    switch (this->mValue)
    {
        case Value::East:
            return Value::North;
        case Value::North:
            return Value::West;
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
        case Value::East:
            return Value::South;
        case Value::North:
            return Value::East;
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
        case Value::East:
            return Value::West;
        case Value::North:
            return Value::South;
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
        case Value::East:
            return tbaricault::math::Vector2<int>::right();
        case Value::North:
            return tbaricault::math::Vector2<int>::down();
        case Value::South:
            return tbaricault::math::Vector2<int>::up();
        case Value::West:
            return tbaricault::math::Vector2<int>::left();
    }
    return 0;
}
