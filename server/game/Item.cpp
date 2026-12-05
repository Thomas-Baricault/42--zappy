#include "Item.hpp"


Item::Item(Value aValue) noexcept
    : mValue(aValue)
{
    return;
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
