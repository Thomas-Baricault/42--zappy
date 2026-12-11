#include <stdexcept>
#include <tbaricault/uniconvert.hpp>

#include "Item.hpp"


int Item::Min() noexcept
{
    return static_cast<int>(Value::Food);
}

int Item::Max() noexcept
{
    return static_cast<int>(Value::Thystame);
}

Item Item::fromName(const std::string &aName)
{
    if (aName == "nourriture")
        return Value::Food;
    if (aName == "linemate")
        return Value::Linemate;
    if (aName == "deraumere")
        return Value::Deraumere;
    if (aName == "sibur")
        return Value::Sibur;
    if (aName == "mendiane")
        return Value::Mendiane;
    if (aName == "phiras")
        return Value::Phiras;
    if (aName == "thystame")
        return Value::Thystame;
    throw std::runtime_error("invalid item name");
}


Item::Item(Value aValue) noexcept
    : mValue(aValue)
{
    return;
}

Item::Item(int aValue)
{
    if (aValue < static_cast<int>(Value::Food) || aValue > static_cast<int>(Value::Thystame))
        throw std::runtime_error("invalid item value");
    this->mValue = static_cast<Value>(aValue);
    return;
}

Item::Item(const std::string &aValue)
    : Item(tbaricault::uniconvert::convert<std::string, int>(aValue))
{
    return;
}


bool Item::operator==(const Item &aOther) const noexcept
{
    return this->mValue == aOther.mValue;
}

Item::operator Item::Value() const noexcept
{
    return this->mValue;
}

Item::operator int() const noexcept
{
    return static_cast<int>(this->mValue);
}

Item::operator std::string() const
{
    return tbaricault::uniconvert::convert<int, std::string>(*this);
}

std::string Item::toName() const
{
    switch (this->mValue)
    {
        case Value::Food:
            return "nourriture";
        case Value::Linemate:
            return "linemate";
        case Value::Deraumere:
            return "deraumere";
        case Value::Sibur:
            return "sibur";
        case Value::Mendiane:
            return "mendiane";
        case Value::Phiras:
            return "phiras";
        case Value::Thystame:
            return "thystame";
    }
    return "";
}


std::size_t std::hash<Item>::operator()(const Item &item) const
{
    return std::hash<Item::Value>{}(item.mValue);
}
