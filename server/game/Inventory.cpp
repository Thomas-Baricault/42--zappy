#include "Inventory.hpp"


Inventory::operator std::string() const
{
    std::string vResult = "{";
    bool vFirst = true;
    for (const auto &[vItem, vCount] : this->mData)
    {
        if (!vFirst)
            vResult += ", ";
        vResult += static_cast<std::string>(vItem) + ' ' + std::to_string(vCount);
        vFirst = false;
    }
    return vResult + '}';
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
