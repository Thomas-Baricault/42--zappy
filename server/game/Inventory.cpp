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

Inventory::iterator Inventory::begin() noexcept
{
    return this->mData.begin();
}

Inventory::iterator Inventory::end() noexcept
{
    return this->mData.end();
}

Inventory::const_iterator Inventory::begin() const noexcept
{
    return this->mData.begin();
}

Inventory::const_iterator Inventory::end() const noexcept
{
    return this->mData.end();
}

Inventory::const_iterator Inventory::cbegin() const noexcept
{
    return this->mData.begin();
}

Inventory::const_iterator Inventory::cend() const noexcept
{
    return this->mData.end();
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
