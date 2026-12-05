#pragma once

#include <unordered_map>

#include "Item.hpp"


class Inventory
{
    private :
        std::unordered_map<Item, int> mData;

    public :
        using iterator = std::unordered_map<Item, int>::iterator;
        using const_iterator = std::unordered_map<Item, int>::const_iterator;

        Inventory() noexcept = default;
        Inventory(const Inventory &aOther) = default;
        Inventory(Inventory &&aOther) noexcept = default;

        ~Inventory() noexcept = default;

        Inventory &operator=(const Inventory &aOther) = default;
        Inventory &operator=(Inventory &&aOther) noexcept = default;

        operator std::string() const;

        iterator begin() noexcept;
        iterator end() noexcept;
        const_iterator begin() const noexcept;
        const_iterator end() const noexcept;
        const_iterator cbegin() const noexcept;
        const_iterator cend() const noexcept;

        void Add(Item aItem);
        bool Remove(Item aItem);
};
