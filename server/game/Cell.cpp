#include "Cell.hpp"
#include "Trantorian.hpp"


Cell::Cell(tbaricault::math::Vector2<int> aPos) noexcept
    : mPos(std::move(aPos))
{
    return;
}


const tbaricault::math::Vector2<int> &Cell::GetPos() const noexcept
{
    return this->mPos;
}

Inventory &Cell::GetItems() noexcept
{
    return this->mItems;
}

std::set<int> &Cell::GetTrantorians() noexcept
{
    return this->mTrantorians;
}

void Cell::Merge(Cell &aOther)
{
    auto &vItems = this->mItems.All();
    for (const auto &[vItem, vCount] : aOther.mItems.All())
    {
        if (vItems.contains(vItem))
            vItems.at(vItem) += vCount;
        else
            vItems[vItem] = vCount;
    }
    aOther.mItems.All().clear();
    auto vTrantorians = aOther.mTrantorians;
    for (auto vId : vTrantorians)
        Trantorian::mAll.at(vId)->Move(this->mPos);
}

Command Cell::Bct() const
{
    std::vector<int> vContent;
    for (int i = Item::Min(); i <= Item::Max(); i++)
        vContent.push_back(this->mItems.Count(i));
    return Command(Command::Bct())
        .SetArg("X", this->mPos.x)
        .SetArg("Y", this->mPos.y)
        .SetVarg("q", vContent);
}
