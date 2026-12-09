#include <stdexcept>

#include "../network/Client.hpp"
#include "../protocol/Command.hpp"
#include "Map.hpp"
#include "Random.hpp"


Map &Map::Instance()
{
    static Map aInstance;
    return aInstance;
}

int Map::Bct(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    std::vector<int> vContent;
    for (const auto &[vItem, vCount] : Map::Instance()[
        tbaricault::math::Vector2<int>(
            aCommand.getArg<tbaricault::cli::Positional<int>>("X"),
            aCommand.getArg<tbaricault::cli::Positional<int>>("Y")
        )
    ].GetItems().All())
    {
        for (int k = 0; k < vCount; k++)
            vContent.push_back(vItem);
    }
    aCommand.getData<Client>()->send(
        Command(aCommand)
            .SetArg<tbaricault::cli::Variadic<int>, std::vector<int>>("q", vContent)
    );
    return 0;
}

int Map::Mct(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand)
{
    for (int y = 0; y < Map::Instance().GetSize().y; y++)
    {
        for (int x = 0; x < Map::Instance().GetSize().x; x++)
        {
            auto vCommand = Command::Bct().GetCommand();
            vCommand.setData(aCommand.getData());
            vCommand.getArg<tbaricault::cli::Positional<int>>("X").setValue(x);
            vCommand.getArg<tbaricault::cli::Positional<int>>("Y").setValue(y);
            Map::Bct(aContext, vCommand);
        }
    }
    return 0;
}

int Map::Msz(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    aCommand.getData<Client>()->send(
        Command(Command::Msz())
            .SetArg<tbaricault::cli::Positional<int>, int>("X", Map::Instance().GetSize().x)
            .SetArg<tbaricault::cli::Positional<int>, int>("Y", Map::Instance().GetSize().y)
    );
    return 0;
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

tbaricault::math::Vector2<int> Map::RandomPos() const noexcept
{
    return tbaricault::math::Vector2<int>(
        Random::Instance().RandInt(0, this->mSize.x - 1),
        Random::Instance().RandInt(0, this->mSize.y - 1)
    );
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
    if (aSize.y < this->mSize.y)
    {
        for (int y = aSize.y; y < this->mSize.y; y++)
            for (int x = 0; x < this->mSize.x; x++)
                this->mData.at(y % aSize.y).at(x).Merge(this->mData.at(y).at(x));
        this->mData.erase(this->mData.begin() + aSize.y, this->mData.end());
    }
    else if (aSize.y > this->mSize.y)
    {
        for (int y = this->mSize.y; y < aSize.y; y++)
        {
            this->mData.push_back({});
            for (int x = 0; x < this->mSize.x; x++)
                this->mData.at(y).emplace_back(tbaricault::math::Vector2<int>(x, y));
        }
    }
    if (aSize.x < this->mSize.x)
    {
        for (int y = 0; y < aSize.y; y++)
        {
            for (int x = aSize.x; x < this->mSize.x; x++)
                this->mData.at(y).at(x % aSize.x).Merge(this->mData.at(y).at(x));
            this->mData.at(y).erase(this->mData.at(y).begin() + aSize.x, this->mData.at(y).end());
        }
    }
    else if (aSize.x > this->mSize.x)
        for (int y = 0; y < aSize.y; y++)
            for (int x = this->mSize.x; x < aSize.x; x++)
                this->mData.at(y).emplace_back(tbaricault::math::Vector2<int>(x, y));
    this->mSize = aSize;
    return;
}

// TODO resources generation
