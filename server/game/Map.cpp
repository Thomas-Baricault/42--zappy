#include <array>
#include <cmath>
#include <stdexcept>

#include "../network/Client.hpp"
#include "../network/Server.hpp"
#include "Map.hpp"
#include "Random.hpp"


static constexpr std::array<float, 7> ResourceDensities{
    0.5f,
    0.3f,
    0.15f,
    0.1f,
    0.1f,
    0.08f,
    0.05f
};


Map &Map::Instance()
{
    static Map aInstance;
    return aInstance;
}

int Map::Bct(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vClient = *aCommand.getData<Client>();
    const int vX = aCommand.getArg<tbaricault::cli::Positional<int>>("X");
    const int vY = aCommand.getArg<tbaricault::cli::Positional<int>>("Y");
    const auto &vSize = Map::Instance().GetSize();
    if (vX < 0 || vX >= vSize.x || vY < 0 || vY >= vSize.y)
    {
        vClient.send(Command(Command::Sbp()));
        return 0;
    }
    vClient.send(Map::Instance()[tbaricault::math::Vector2<int>(vX, vY)].Bct());
    return 0;
}

int Map::Mct(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vClient = *aCommand.getData<Client>();
    for (int y = 0; y < Map::Instance().GetSize().y; y++)
        for (int x = 0; x < Map::Instance().GetSize().x; x++)
            vClient.send(Map::Instance()[{x, y}].Bct());
    return 0;
}

int Map::Mgn(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vClient = *aCommand.getData<Client>();
    Map::Instance().Generate();
    for (int y = 0; y < Map::Instance().GetSize().y; y++)
        for (int x = 0; x < Map::Instance().GetSize().x; x++)
            vClient.send(Map::Instance()[{x, y}].Bct());
    return 0;
}

int Map::Mrz(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vClient = *aCommand.getData<Client>();
    const int vX = aCommand.getArg<tbaricault::cli::Positional<int>>("X");
    const int vY = aCommand.getArg<tbaricault::cli::Positional<int>>("Y");
    if (vX < 1 || vX > 60 || vY < 1 || vY > 60)
    {
        vClient.send(Command(Command::Sbp()));
        return 0;
    }
    Map::Instance().Resize(tbaricault::math::Vector2<int>(vX, vY));
    vClient.send(Map::Instance().Msz());
    for (int y = 0; y < Map::Instance().GetSize().y; y++)
        for (int x = 0; x < Map::Instance().GetSize().x; x++)
            vClient.send(Map::Instance()[{x, y}].Bct());
    return 0;
}

int Map::Msz(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    aCommand.getData<Client>()->send(Map::Instance().Msz());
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

void Map::Generate()
{
    for (int i = Item::Min; i <= Item::Max; i++)
    {
        const int vTarget = static_cast<int>(std::ceil(this->mSize.x * this->mSize.y * ResourceDensities[i]));
        for (int j = 0; j < vTarget; j++)
            (*this)[this->RandomPos()].GetItems().Add(i);
    }
    return;
}

void Map::Replenish()
{
    if (this->mSize.x <= 0 || this->mSize.y <= 0)
        return;

    std::array<int, 7> vCounts{};
    for (int y = 0; y < this->mSize.y; y++)
        for (int x = 0; x < this->mSize.x; x++)
            for (int i = Item::Min; i <= Item::Max; i++)
                vCounts[i] += this->mData.at(y).at(x).GetItems().Count(i);

    for (int i = Item::Min; i <= Item::Max; i++)
    {
        const int vTarget = static_cast<int>(std::ceil(this->mSize.x * this->mSize.y * ResourceDensities[i]));
        for (int j = vCounts[i]; j < vTarget; j++)
        {
            Cell &vCell = (*this)[this->RandomPos()];
            vCell.GetItems().Add(i);
            Server::Instance().PushEvent(vCell.Bct());
        }
    }
    return;
}

Command Map::Msz() const
{
    return Command(Command::Msz())
        .SetArg("X", this->mSize.x)
        .SetArg("Y", this->mSize.y);
}
