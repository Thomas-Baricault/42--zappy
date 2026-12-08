#include "Cell.hpp"
#include "Trantorian.hpp"


Inventory &Cell::GetItems() noexcept
{
    return this->mItems;
}

std::set<int> &Cell::GetTrantorians() noexcept
{
    return this->mTrantorians;
}
