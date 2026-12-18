#include <stdexcept>

#include "../network/Server.hpp"
#include "Incantation.hpp"
#include "Map.hpp"
#include "Trantorian.hpp"


Incantation::Incantation(const Trantorian &aTrantorian)
    : mPos(aTrantorian.GetPos())
    , mLevel(aTrantorian.GetLevel())
{
    switch (this->mLevel)
    {
        case 1:
        {
            this->mPlayers = 1;
            this->mNeeds[Item::Value::Linemate] = 1;
            break;
        }
        case 2:
        {
            this->mPlayers = 2;
            this->mNeeds[Item::Value::Linemate] = 1;
            this->mNeeds[Item::Value::Deraumere] = 1;
            this->mNeeds[Item::Value::Sibur] = 1;
            break;
        }
        case 3:
        {
            this->mPlayers = 2;
            this->mNeeds[Item::Value::Linemate] = 2;
            this->mNeeds[Item::Value::Sibur] = 1;
            this->mNeeds[Item::Value::Phiras] = 2;
            break;
        }
        case 4:
        {
            this->mPlayers = 4;
            this->mNeeds[Item::Value::Linemate] = 1;
            this->mNeeds[Item::Value::Deraumere] = 1;
            this->mNeeds[Item::Value::Sibur] = 2;
            this->mNeeds[Item::Value::Phiras] = 1;
            break;
        }
        case 5:
        {
            this->mPlayers = 4;
            this->mNeeds[Item::Value::Linemate] = 1;
            this->mNeeds[Item::Value::Deraumere] = 2;
            this->mNeeds[Item::Value::Sibur] = 1;
            this->mNeeds[Item::Value::Mendiane] = 3;
            break;
        }
        case 6:
        {
            this->mPlayers = 6;
            this->mNeeds[Item::Value::Linemate] = 1;
            this->mNeeds[Item::Value::Deraumere] = 2;
            this->mNeeds[Item::Value::Sibur] = 3;
            this->mNeeds[Item::Value::Phiras] = 1;
            break;
        }
        case 7:
        {
            this->mPlayers = 6;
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
    return;
}


std::set<int> Incantation::GetPlayers() const
{
    std::set<int> vResult;
    for (auto vId : Map::Instance()[this->mPos].GetTrantorians())
        if (Trantorian::mAll[vId]->GetLevel() == this->mLevel)
            vResult.insert(vId);
    return vResult;
}

bool Incantation::Check() const noexcept
{
    if (static_cast<int>(this->GetPlayers().size()) < this->mPlayers)
        return false;
    auto &vCell = Map::Instance()[this->mPos];
    for (const auto &[vItem, vCount] : this->mNeeds)
        if (vCell.GetItems().Count(vItem) < vCount)
            return false;
    return true;
}

void Incantation::Apply() const
{
    auto &vCell = Map::Instance()[this->mPos];
    for (const auto &[vItem, vCount] : this->mNeeds)
        for (int i = 0; i < vCount; i++)
            vCell.GetItems().Remove(vItem);
    for (auto vId : this->GetPlayers())
        Trantorian::mAll[vId]->Elevate();
    Server::Instance().PushEvent(vCell.Bct());
    return;
}
