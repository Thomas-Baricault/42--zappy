#include "Map.hpp"


Map::Map(Map &&aOther) noexcept
    : mSize(aOther.mSize)
    , mData(aOther.mData)
{
    aOther.mSize = 0;
    aOther.mData.clear();
    return;
}

Map::Map(const tbaricault::math::Vector2<int> &aSize)
    : mSize(aSize)
    , mData(aSize.y, std::vector<Trantorian *>(aSize.x, nullptr))
{
    return;
}

Map &Map::operator=(Map &&aOther) noexcept
{
    if (&aOther == this)
        return *this;
    aOther.mSize = aOther.mSize;
    aOther.mData = aOther.mData;
    aOther.mSize = 0;
    aOther.mData.clear();
    return *this;
}
