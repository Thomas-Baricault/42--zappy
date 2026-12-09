#include "Inventory.hpp"


const std::unordered_map<Item, int> &Inventory::All() const noexcept
{
    return this->mData;
}

std::unordered_map<Item, int> &Inventory::All() noexcept
{
    return this->mData;
}

void Inventory::Add(Item aItem)
{
    this->mData[aItem]++;
    return;
}

bool Inventory::Remove(Item aItem)
{
    if (!this->mData.contains(aItem))
        return false;
    if (--this->mData.at(aItem) == 0)
        this->mData.erase(aItem);
    return true;
}
