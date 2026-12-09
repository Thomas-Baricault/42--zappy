#include <stdexcept>
#include <tbaricault/uniconvert.hpp>

#include "../network/Client.hpp"
#include "../protocol/Response.hpp"
#include "Egg.hpp"
#include "Map.hpp"
#include "Team.hpp"
#include "Trantorian.hpp"
#include "View.hpp"


std::unordered_map<int, std::unique_ptr<Trantorian>> Trantorian::mAll = {};

Trantorian &Trantorian::New(const std::string &aTeam)
{
    auto vPtr = std::make_unique<Trantorian>(aTeam, Map::Instance().RandomPos());
    int vId = vPtr->mId;
    Trantorian::mAll[vId] = std::move(vPtr);
    return *Trantorian::mAll[vId];
}

Trantorian &Trantorian::New(const Egg &aEgg)
{
    auto vPtr = std::make_unique<Trantorian>(aEgg.GetTeam().GetName(), aEgg.GetPos());
    int vId = vPtr->mId;
    Trantorian::mAll[vId] = std::move(vPtr);
    return *Trantorian::mAll[vId];
}

int Trantorian::Advance(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vTrantorian = *aCommand.getData<Trantorian>();
    vTrantorian.Move(vTrantorian.mDirection);
    vTrantorian.mClient->send(Response::Ok());
    return 0;
}

int Trantorian::Broadcast(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vTrantorian = *aCommand.getData<Trantorian>();
    const std::string &vMessage = aCommand.getArg<tbaricault::cli::Positional<std::string>>("texte");
    for (const auto &[vId, vPtr] : Trantorian::mAll)
    {
        if (vId == vTrantorian.mId)
            continue;
        Trantorian &vOther = *vPtr;
        int vFrom;
        if (vOther.mPos == vTrantorian.mPos)
            vFrom = 0;
        else
        {
            tbaricault::math::Vector2<int> vDistance = vOther.mPos - vTrantorian.mPos;
            tbaricault::math::Vector2<int> vSize = Map::Instance().GetSize();
            vDistance.x -= vSize.x * std::round(vDistance.x / vSize.x);
            vDistance.y -= vSize.y * std::round(vDistance.y / vSize.y);
            if (std::abs(vDistance.x) == std::abs(vDistance.y))
            {
                if (vDistance.x < 0)
                    vFrom = vDistance.y < 0 ? 4 : 6;
                else
                    vFrom = vDistance.y < 0 ? 2 : 8;
            }
            else if (std::abs(vDistance.x) > std::abs(vDistance.y))
                vFrom = vDistance.x < 0 ? 5 : 1;
            else
                vFrom = vDistance.y < 0 ? 3 : 7;
        }
        vOther.mClient->send(Response::Message(vFrom, vMessage));
    }
    vTrantorian.mClient->send(Response::Ok());
    return 0;
}

int Trantorian::ConnectNbr(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vTrantorian = *aCommand.getData<Trantorian>();
    vTrantorian.mClient->send(
        tbaricault::uniconvert::convert<
            int,
            std::string
        >(vTrantorian.GetTeam().GetFree())
    );
    return 0;
}

int Trantorian::Drop(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vTrantorian = *aCommand.getData<Trantorian>();
    try
    {
        Item vItem(aCommand.getArg<tbaricault::cli::Positional<std::string>>("object"));
        if (!vTrantorian.mInventory.Remove(vItem))
        {
            Map::Instance()[vTrantorian.mPos].GetItems().Add(vItem);
            vTrantorian.mClient->send(Response::Ok());
            return 0;
        }
    }
    catch (const std::exception &)
    {
    }
    vTrantorian.mClient->send(Response::Ko());
    return 0;
}

int Trantorian::Fork(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    // TODO
    auto &vTrantorian = *aCommand.getData<Trantorian>();
    Egg::New(vTrantorian.mTeam, vTrantorian.mPos);
    vTrantorian.mClient->send(Response::Ok());
    return 0;
}

int Trantorian::Incantation(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    // TODO
    auto &vTrantorian = *aCommand.getData<Trantorian>();
    vTrantorian.mClient->send(Response::Ok());
    return 0;
}

int Trantorian::Inventory(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vTrantorian = *aCommand.getData<Trantorian>();
    vTrantorian.mClient->send(Response(vTrantorian.mInventory));
    return 0;
}

int Trantorian::Kick(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vTrantorian = *aCommand.getData<Trantorian>();
    std::set<int> vPlayers = Map::Instance()[vTrantorian.mPos].GetTrantorians();
    for (auto vId : vPlayers)
    {
        if (vId != vTrantorian.mId)
        {
            Trantorian &vOther = *Trantorian::mAll.at(vId);
            vOther.Move(vTrantorian.mDirection);
            vOther.mClient->send(Response::Move(vTrantorian.mDirection.Opposite()));
        }
    }
    vTrantorian.mClient->send(Response::Ok());
    return 0;
}

int Trantorian::Left(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vTrantorian = *aCommand.getData<Trantorian>();
    vTrantorian.mDirection = vTrantorian.mDirection.Left();
    vTrantorian.mClient->send(Response::Ok());
    return 0;
}

int Trantorian::Right(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vTrantorian = *aCommand.getData<Trantorian>();
    vTrantorian.mDirection = vTrantorian.mDirection.Right();
    vTrantorian.mClient->send(Response::Ok());
    return 0;
}

int Trantorian::See(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vTrantorian = *aCommand.getData<Trantorian>();
    vTrantorian.mClient->send(Response(View(vTrantorian)));
    return 0;
}

int Trantorian::Take(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vTrantorian = *aCommand.getData<Trantorian>();
    try
    {
        Item vItem(aCommand.getArg<tbaricault::cli::Positional<std::string>>("object"));
        if (Map::Instance()[vTrantorian.mPos].GetItems().Remove(vItem))
        {
            if (vItem == Item::Value::Food)
                vTrantorian.mLifeUnits += 126;
            else
                vTrantorian.mInventory.Add(vItem);
            vTrantorian.mClient->send(Response::Ok());
            return 0;
        }
    }
    catch (const std::exception &)
    {
    }
    vTrantorian.mClient->send(Response::Ko());
    return 0;
}


Trantorian::Trantorian(std::string aTeam, tbaricault::math::Vector2<int> aPos, bool aFromEgg)
    : mTeam(std::move(aTeam))
    , mPos(std::move(aPos))
    , mDirection(Direction::Random())
    , mFromEgg(aFromEgg)
{
    while (Trantorian::mAll.contains(this->mId))
        this->mId++;
    this->GetTeam().Register(*this);
    Map::Instance()[aPos].GetTrantorians().insert(this->mId);
    return;
}


int Trantorian::GetId() const noexcept
{
    return this->mId;
}

Team &Trantorian::GetTeam() const
{
    return *Team::mAll.at(this->mTeam);
}

int Trantorian::GetLifeUnit() const noexcept
{
    return this->mLifeUnits;
}

int Trantorian::GetLevel() const noexcept
{
    return this->mLevel;
}

const tbaricault::math::Vector2<int> &Trantorian::GetPos() const noexcept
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

void Trantorian::Destroy()
{
    if (this->mClient)
    {
        this->mClient->send(Response::Dead());
        this->mClient->close();
    }
    this->GetTeam().Unregister(*this);
    Map::Instance()[this->mPos].GetTrantorians().erase(this->mId);
    Trantorian::mAll.erase(this->mId);
    return;
}

void Trantorian::Move(const tbaricault::math::Vector2<int> &aPos)
{
    Map::Instance()[this->mPos].GetTrantorians().erase(this->mId);
    this->mPos = aPos;
    Map::Instance()[this->mPos].GetTrantorians().insert(this->mId);
    return;
}

void Trantorian::Move(Direction aDirection)
{
    this->Move(Map::Instance().Clamp(this->mPos + aDirection.Vector()));
    return;
}

void Trantorian::Run(int aTime)
{
    while (aTime)
    {
        int vUsed = std::min(this->mLifeUnits, aTime);
        aTime -= vUsed;
        this->mLifeUnits -= vUsed;
        if (this->mClient)
            this->mClient->Run(vUsed);
        if (this->mLifeUnits == 0)
        {
            this->Destroy();
            break;
        }
    }
    return;
}
