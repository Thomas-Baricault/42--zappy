

// #include "../network/Client.hpp"
// #include "Game.hpp"
// #include "Item.hpp"


#include "Map.hpp"
#include "Team.hpp"
#include "Trantorian.hpp"


// Trantorian::Trantorian(Client &aClient, Game &aGame, int aId, std::string aTeam) noexcept
//     : mClient(aClient)
//     , mGame(aGame)
//     , mId(aId)
//     , mTeam(std::move(aTeam))
//     , mDirection(aGame.RandInt(0, 3))
// {
//     const auto &vSize = aGame.GetMap().GetSize();
//     this->mPos.x = aGame.RandInt(0, vSize.x - 1);
//     this->mPos.y = aGame.RandInt(0, vSize.y - 1);
//     return;
// }

Trantorian::Trantorian(std::string aTeam) noexcept
    : mTeam(std::move(aTeam))
    , mDirection(Direction::Random())
{
    // TODO trantorian initialization
    return;
}


std::unordered_map<int, std::shared_ptr<Trantorian>> Trantorian::mAll = {};

std::shared_ptr<Trantorian> Trantorian::New(const std::string &aTeam)
{
    auto vPtr = std::make_shared<Trantorian>(aTeam);
    Trantorian::mAll[vPtr->mId] = vPtr;
    return vPtr;
}

// Trantorian::~Trantorian()
// {
//     this->mGame.Unregister(this->mId);
//     return;
// }

const std::string &Trantorian::GetTeam() const noexcept
{
    return this->mTeam;
}

int Trantorian::GetId() const noexcept
{
    return this->mId;
}

int Trantorian::GetLevel() const noexcept
{
    return this->mLevel;
}

int Trantorian::GetLifeUnit() const noexcept
{
    return this->mLifeUnits;
}

tbaricault::math::Vector2<int> Trantorian::GetPos() const noexcept
{
    return this->mPos;
}

Direction Trantorian::GetDirection() const noexcept
{
    return this->mDirection;
}

const Inventory &Trantorian::GetInventory() const noexcept
{
    return this->mInventory;
}

// View Trantorian::GetView() const
// {
//     return View(this->mGame.GetMap(), *this);
// }

bool Trantorian::Run(int aValue) noexcept
{
    this->mLifeUnits = std::max(this->mLifeUnits - aValue, 0);
    if (this->mLifeUnits > 0)
        return true;
    Team::mAll.at(this->mTeam)->Unregister(this->mId);
    Trantorian::mAll.erase(this->mId);
    return false;
}

// void Trantorian::Left() noexcept
// {
//     this->mDirection = this->mDirection.Left();
//     return;
// }

// void Trantorian::Right() noexcept
// {
//     this->mDirection = this->mDirection.Right();
//     return;
// }

// void Trantorian::Advance() noexcept
// {
//     this->Move(this->mDirection);
//     return;
// }

// bool Trantorian::Take(const std::string &aItem)
// {
//     try
//     {
//         Item vItem(aItem);
//         if (!this->mGame.GetMap()[this->mPos].GetItems().Remove(vItem))
//             return false;
//         if (vItem == Item::Value::Food)
//             this->mLifeUnits += 126;
//         else
//             this->mInventory.Add(vItem);
//         return true;
//     }
//     catch(const std::runtime_error &)
//     {
//         return false;
//     }
    
// }

// bool Trantorian::Drop(const std::string &aItem)
// {
//     try
//     {
//         Item vItem(aItem);
//         if (!this->mInventory.Remove(vItem))
//             return false;
//         this->mGame.GetMap()[this->mPos].GetItems().Add(vItem);
//         return true;
//     }
//     catch(const std::runtime_error &)
//     {
//         return false;
//     }
// }

// void Trantorian::Kick()
// {
//     std::set<int> vPlayers = this->mGame.GetMap()[this->mPos].GetTrantorians();
//     for (auto vId : vPlayers)
//         if (vId != this->mId)
//             (*this->mGame.GetTrantorian(vId)).Move(this->mDirection, true);
//     return;
// }

// void Trantorian::Move(Direction aDirection, bool aNotify)
// {
//     this->mGame.GetMap()[this->mPos].GetTrantorians().erase(this->mId);
//     this->mPos += aDirection.Vector();
//     this->mPos = this->mGame.GetMap().Clamp(this->mPos);
//     this->mGame.GetMap()[this->mPos].GetTrantorians().insert(this->mId);
//     if (aNotify)
//         this->mClient.send("deplacement " + static_cast<std::string>(aDirection.Opposite()) + '\n');
//     return;
// }

// void Trantorian::Broadcast(const std::string &aMessage)
// {
//     for (const auto &[vId, vPtr] : this->mGame.GetTrantorians())
//     {
//         if (vId == this->mId)
//             continue;
//         Trantorian &vOther = *vPtr;
//         int vFrom;
//         if (vOther.mPos == this->mPos)
//             vFrom = 0;
//         else
//         {
//             tbaricault::math::Vector2<int> vDistance = vOther.mPos - this->mPos;
//             tbaricault::math::Vector2<int> vSize = this->mGame.GetMap().GetSize();
//             vDistance.x -= vSize.x * std::round(vDistance.x / vSize.x);
//             vDistance.y -= vSize.y * std::round(vDistance.y / vSize.y);
//             if (std::abs(vDistance.x) == std::abs(vDistance.y))
//             {
//                 if (vDistance.x < 0)
//                     vFrom = vDistance.y < 0 ? 4 : 6;
//                 else
//                     vFrom = vDistance.y < 0 ? 2 : 8;
//             }
//             else if (std::abs(vDistance.x) > std::abs(vDistance.y))
//                 vFrom = vDistance.x < 0 ? 5 : 1;
//             else
//                 vFrom = vDistance.y < 0 ? 3 : 7;
//             vOther.mClient.send("message " + tbaricault::uniconvert::convert<int, std::string>(vFrom) + ',' + aMessage);
//         }
//     }
// }
