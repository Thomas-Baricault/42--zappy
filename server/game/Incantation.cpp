#include <stdexcept>

#include "../network/Client.hpp"
#include "../network/Server.hpp"
#include "Incantation.hpp"
#include "Map.hpp"
#include "Trantorian.hpp"


Incantation::Incantation(const Trantorian &aTrantorian)
    : mPos(aTrantorian.GetPos())
    , mLevel(aTrantorian.GetLevel())
    , mRequiredPlayers(0)
{
    switch (this->mLevel)
    {
        case 1:
        {
            this->mRequiredPlayers = 1;
            this->mNeeds[Item::Value::Linemate] = 1;
            break;
        }
        case 2:
        {
            this->mRequiredPlayers = 2;
            this->mNeeds[Item::Value::Linemate] = 1;
            this->mNeeds[Item::Value::Deraumere] = 1;
            this->mNeeds[Item::Value::Sibur] = 1;
            break;
        }
        case 3:
        {
            this->mRequiredPlayers = 2;
            this->mNeeds[Item::Value::Linemate] = 2;
            this->mNeeds[Item::Value::Sibur] = 1;
            this->mNeeds[Item::Value::Phiras] = 2;
            break;
        }
        case 4:
        {
            this->mRequiredPlayers = 4;
            this->mNeeds[Item::Value::Linemate] = 1;
            this->mNeeds[Item::Value::Deraumere] = 1;
            this->mNeeds[Item::Value::Sibur] = 2;
            this->mNeeds[Item::Value::Phiras] = 1;
            break;
        }
        case 5:
        {
            this->mRequiredPlayers = 4;
            this->mNeeds[Item::Value::Linemate] = 1;
            this->mNeeds[Item::Value::Deraumere] = 2;
            this->mNeeds[Item::Value::Sibur] = 1;
            this->mNeeds[Item::Value::Mendiane] = 3;
            break;
        }
        case 6:
        {
            this->mRequiredPlayers = 6;
            this->mNeeds[Item::Value::Linemate] = 1;
            this->mNeeds[Item::Value::Deraumere] = 2;
            this->mNeeds[Item::Value::Sibur] = 3;
            this->mNeeds[Item::Value::Phiras] = 1;
            break;
        }
        case 7:
        {
            this->mRequiredPlayers = 6;
            this->mNeeds[Item::Value::Linemate] = 2;
            this->mNeeds[Item::Value::Deraumere] = 2;
            this->mNeeds[Item::Value::Sibur] = 2;
            this->mNeeds[Item::Value::Mendiane] = 2;
            this->mNeeds[Item::Value::Phiras] = 2;
            this->mNeeds[Item::Value::Thystame] = 1;
            break;
        }
        default:
            throw std::runtime_error("bad incantation level");
    }
    for (auto vId : Map::Instance()[this->mPos].GetTrantorians())
        if (Trantorian::mAll.at(vId)->GetLevel() == this->mLevel)
            this->mParticipants.insert(vId);
    return;
}


const std::set<int> &Incantation::GetPlayers() const noexcept
{
    return this->mParticipants;
}

bool Incantation::Check() const noexcept
{
    if (static_cast<int>(this->mParticipants.size()) < this->mRequiredPlayers)
        return false;
    auto &vCell = Map::Instance()[this->mPos];
    for (const auto &[vItem, vCount] : this->mNeeds)
        if (vCell.GetItems().Count(vItem) < vCount)
            return false;
    return true;
}

bool Incantation::Begin()
{
    if (this->mStarted || !this->Check())
        return false;

    auto &vCell = Map::Instance()[this->mPos];
    for (const auto &[vItem, vCount] : this->mNeeds)
        for (int i = 0; i < vCount; i++)
            vCell.GetItems().Remove(vItem);
    Server::Instance().PushEvent(vCell.Bct());
    this->mStarted = true;
    return true;
}

bool Incantation::IsStarted() const noexcept
{
    return this->mStarted;
}

void Incantation::Apply()
{
    if (!this->mStarted)
        return;

    for (auto vId : this->mParticipants)
    {
        if (!Trantorian::mAll.contains(vId))
            continue;
        Trantorian &vTrantorian = *Trantorian::mAll.at(vId);
        if (vTrantorian.mClient)
            vTrantorian.mClient->SetIncanting(false);
        vTrantorian.Elevate();
    }
    Server::Instance().PushEvent(Map::Instance()[this->mPos].Bct());
    this->mStarted = false;
    return;
}

void Incantation::Cancel()
{
    if (!this->mStarted)
        return;

    auto &vCell = Map::Instance()[this->mPos];
    for (const auto &[vItem, vCount] : this->mNeeds)
        for (int i = 0; i < vCount; i++)
            vCell.GetItems().Add(vItem);
    for (auto vId : this->mParticipants)
    {
        if (!Trantorian::mAll.contains(vId))
            continue;
        Trantorian &vTrantorian = *Trantorian::mAll.at(vId);
        if (vTrantorian.mClient)
            vTrantorian.mClient->SetIncanting(false);
    }
    Server::Instance().PushEvent(vCell.Bct());
    this->mStarted = false;
    return;
}
