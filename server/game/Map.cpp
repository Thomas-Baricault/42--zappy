#include <stdexcept>
#include <utility>

#include "Map.hpp"


Map::Map(Map &&aOther) noexcept
    : mSize(std::move(aOther.mSize)), mData(std::move(aOther.mData))
{
    aOther.mSize = 0;
    return;
}

Map::Map(const tbaricault::math::Vector2<int> &aSize)
    : mSize(aSize), mData(aSize.y, std::vector<Cell>(aSize.x))
{
    if (aSize.x < 1)
        throw std::runtime_error("map width must be greater than 0");
    if (aSize.y < 1)
        throw std::runtime_error("map height must be greater than 0");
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
    if (aPos.x < 0)
        aPos.x += this->mSize.x;
    if (aPos.x >= this->mSize.x)
        aPos.x -= this->mSize.x;
    if (aPos.y < 0)
        aPos.y += this->mSize.y;
    if (aPos.y >= this->mSize.y)
        aPos.y -= this->mSize.y;
    return aPos;
}
