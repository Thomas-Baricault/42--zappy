#pragma once

#include <unordered_map>

#include "Item.hpp"


class Inventory
{
    private :
        std::unordered_map<Item, int> mData;

    public :
        Inventory() noexcept = default;
        Inventory(const Inventory &aOther) = default;
        Inventory(Inventory &&aOther) noexcept = default;

        ~Inventory() noexcept = default;

        Inventory &operator=(const Inventory &aOther) = default;
        Inventory &operator=(Inventory &&aOther) noexcept = default;

        const std::unordered_map<Item, int> &All() const noexcept;
        std::unordered_map<Item, int> &All() noexcept;

        int Count(Item aItem) const noexcept;
        void Add(Item aItem);
        bool Remove(Item aItem);
};
