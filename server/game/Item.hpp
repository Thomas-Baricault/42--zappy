#pragma once

#include <string>


class Item final
{
    public :
        enum class Value
        {
            Food = 0,
            Linemate = 1,
            Deraumere = 2,
            Sibur = 3,
            Mendiane = 4,
            Phiras = 5,
            Thystame = 6,
        };

        static constexpr int Min = static_cast<int>(Value::Food);
        static constexpr int Max = static_cast<int>(Value::Thystame);

        Value mValue;

        static Item fromName(const std::string &aName);

        Item(const Item &aOther) noexcept = default;
        Item(Item &&aOther) noexcept = default;
        Item(Value aValue = Value::Food) noexcept;
        Item(int aValue);
        Item(const std::string &aValue);

        ~Item() noexcept = default;

        Item &operator=(const Item &aOther) noexcept = default;
        Item &operator=(Item &&aOther) noexcept = default;

        bool operator==(const Item &aOther) const noexcept;

        operator Value() const noexcept;
        operator int() const noexcept;
        operator std::string() const;

        std::string toName() const;
};


template <>
struct std::hash<Item>
{
    std::size_t operator()(const Item &item) const;
};
