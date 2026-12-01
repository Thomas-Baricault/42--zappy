#include <utility>

#include "game/Map.hpp"


namespace game
{

Map::Map(Map &&aOther) noexcept
    : mSize(std::move(aOther.mSize)), mData(std::move(aOther.mData))
{
    return;
}

Map::Map(const tbaricault::math::Vector2<int> &aSize)
    : mSize(aSize), mData(aSize.y, std::vector<Cell>(aSize.x))
{
    return;
}

Map &Map::operator=(Map &&aOther) noexcept
{
    if (&aOther == this)
        return *this;
    mSize = std::move(aOther.mSize);
    mData = std::move(aOther.mData);
    return *this;
}

}  // namespace game
