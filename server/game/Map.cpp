#include <stdexcept>

#include "Map.hpp"


Map &Map::Instance()
{
    static Map aInstance;
    return aInstance;
}


Map::Map(Map &&aOther) noexcept
    : mSize(std::move(aOther.mSize))
    , mData(std::move(aOther.mData))
{
    aOther.mSize = 0;
    return;
}


Map &Map::operator=(Map &&aOther) noexcept
{
    if (&aOther == this)
        return *this;
    mSize = std::move(aOther.mSize);
    mData = std::move(aOther.mData);
    aOther.mSize = 0;
    return *this;
}

const Cell& Map::operator[](const tbaricault::math::Vector2<int> &aPos) const
{
    return this->mData.at(aPos.y).at(aPos.x);
}

Cell& Map::operator[](const tbaricault::math::Vector2<int> &aPos)
{
    return this->mData.at(aPos.y).at(aPos.x);
}

const tbaricault::math::Vector2<int> &Map::GetSize() const noexcept
{
    return this->mSize;
}

tbaricault::math::Vector2<int> Map::Clamp(tbaricault::math::Vector2<int> aPos) const noexcept
{
    while (aPos.x < 0)
        aPos.x += this->mSize.x;
    while (aPos.x >= this->mSize.x)
        aPos.x -= this->mSize.x;
    while (aPos.y < 0)
        aPos.y += this->mSize.y;
    while (aPos.y >= this->mSize.y)
        aPos.y -= this->mSize.y;
    return aPos;
}

void Map::Resize(const tbaricault::math::Vector2<int> &aSize)
{
    if (aSize.x < 1)
        throw std::runtime_error("map width must be greater than 0");
    if (aSize.y < 1)
        throw std::runtime_error("map height must be greater than 0");
    this->mSize = aSize;
    this->mData = std::vector<std::vector<Cell>>(aSize.y, std::vector<Cell>(aSize.x));
    // TODO real map resize
    return;
}
