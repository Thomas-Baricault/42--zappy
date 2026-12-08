#pragma once

#include <string>


class Item final
{
    public :
        enum class Value
        {
            Deraumere,
            Food,
            Linemate,
            Mendiane,
            Phiras,
            Sibur,
            Thystame,
        };

        Value mValue;

        Item() = delete;
        Item(const Item &aOther) noexcept = default;
        Item(Item &&aOther) noexcept = default;
        Item(Value aValue) noexcept;
        Item(const std::string &aName);

        ~Item() noexcept = default;

        Item &operator=(const Item &aOther) noexcept = default;
        Item &operator=(Item &&aOther) noexcept = default;

        operator Value() const noexcept;
        operator std::string() const;
};


template <>
struct std::hash<Item>
{
    std::size_t operator()(const Item &item) const;
};
