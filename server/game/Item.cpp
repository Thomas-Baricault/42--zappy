#include <stdexcept>

#include "Item.hpp"


Item::Item(Value aValue) noexcept
    : mValue(aValue)
{
    return;
}

Item::Item(const std::string &aName)
{
    if (aName == "deraumere")
        this->mValue = Value::Deraumere;
    else if (aName == "nourriture")
        this->mValue = Value::Food;
    else if (aName == "linemate")
        this->mValue = Value::Linemate;
    else if (aName == "mendiane")
        this->mValue = Value::Mendiane;
    else if (aName == "phiras")
        this->mValue = Value::Phiras;
    else if (aName == "sibur")
        this->mValue = Value::Sibur;
    else if (aName == "thystame")
        this->mValue = Value::Thystame;
    else
        throw std::runtime_error("invalid item name");
}


Item::operator Item::Value() const noexcept
{
    return this->mValue;
}

Item::operator std::string() const
{
    switch (this->mValue)
    {
        case Value::Deraumere:
            return "deraumere";
        case Value::Food:
            return "nourriture";
        case Value::Linemate:
            return "linemate";
        case Value::Mendiane:
            return "mendiane";
        case Value::Phiras:
            return "phiras";
        case Value::Sibur:
            return "sibur";
        case Value::Thystame:
            return "thystame";
    }
    return "";
}


std::size_t std::hash<Item>::operator()(const Item &item) const
{
    return std::hash<Item::Value>{}(item.mValue);
}
