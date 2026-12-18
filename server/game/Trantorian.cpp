#include <cmath>
#include <memory>
#include <numbers>
#include <stdexcept>
#include <tbaricault/uniconvert.hpp>

#include "../network/Client.hpp"
#include "../network/Server.hpp"
#include "../protocol/Command.hpp"
#include "../protocol/Response.hpp"
#include "Egg.hpp"
#include "Incantation.hpp"
#include "Map.hpp"
#include "Team.hpp"
#include "Trantorian.hpp"


std::unordered_map<int, std::unique_ptr<Trantorian>> Trantorian::mAll = {};

static int GetBroadcastDirection(const Trantorian &aReceiver, const Trantorian &aEmitter)
{
    if (aReceiver.GetPos() == aEmitter.GetPos())
        return 0;

    tbaricault::math::Vector2<int> vDistance = aEmitter.GetPos() - aReceiver.GetPos();
    const tbaricault::math::Vector2<int> &vSize = Map::Instance().GetSize();
    vDistance.x -= vSize.x * std::round(static_cast<double>(vDistance.x) / vSize.x);
    vDistance.y -= vSize.y * std::round(static_cast<double>(vDistance.y) / vSize.y);

    const Direction vDirection = aReceiver.GetDirection();
    const tbaricault::math::Vector2<int> vForward = vDirection.Vector();
    const tbaricault::math::Vector2<int> vLeft = vDirection.Left().Vector();
    const double vForwardDistance = vDistance.x * vForward.x + vDistance.y * vForward.y;
    const double vLeftDistance = vDistance.x * vLeft.x + vDistance.y * vLeft.y;
    const double vAngle = std::atan2(vLeftDistance, vForwardDistance);
    int vSector = static_cast<int>(std::lround(vAngle / (std::numbers::pi / 4.0)));
    vSector = (vSector % 8 + 8) % 8;
    return vSector + 1;
}

Trantorian &Trantorian::New(const std::string &aTeam)
{
    auto vPtr = std::make_unique<Trantorian>(aTeam, Map::Instance().RandomPos());
    int vId = vPtr->mId;
    Trantorian::mAll[vId] = std::move(vPtr);
    return *Trantorian::mAll[vId];
}

Trantorian &Trantorian::New(Egg &aEgg)
{
    auto vPtr = std::make_unique<Trantorian>(aEgg.GetTeam().GetName(), aEgg.GetPos(), true);
    int vId = vPtr->mId;
    Trantorian::mAll[vId] = std::move(vPtr);
    Server::Instance().PushEvent(aEgg.Ebo());
    aEgg.Destroy();
    return *Trantorian::mAll[vId];
}

int Trantorian::Advance(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vClient = *aCommand.getData<Client>();
    auto &vTrantorian = *vClient.mTrantorian;
    vTrantorian.Move(vTrantorian.mDirection);
    Server::Instance().PushEvent(vTrantorian.Ppo());
    vClient.send(Response::Ok());
    return 0;
}

int Trantorian::Broadcast(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vClient = *aCommand.getData<Client>();
    auto &vTrantorian = *vClient.mTrantorian;
    const std::string &vMessage = aCommand.getArg<tbaricault::cli::Positional<std::string>>("texte");
    for (const auto &[vId, vPtr] : Trantorian::mAll)
    {
        if (vId == vTrantorian.mId)
            continue;
        Trantorian &vOther = *vPtr;
        if (vOther.mClient)
            vOther.mClient->send(Response::Message(GetBroadcastDirection(vOther, vTrantorian), vMessage));
    }
    Server::Instance().PushEvent(Command(Command::Pbc())
        .SetArg("n", vTrantorian.mId)
        .SetArg("M", vMessage));
    vClient.send(Response::Ok());
    return 0;
}

int Trantorian::ConnectNbr(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vClient = *aCommand.getData<Client>();
    auto &vTrantorian = *vClient.mTrantorian;
    vClient.send(
        tbaricault::uniconvert::convert<
            int,
            std::string
        >(vTrantorian.GetTeam().GetFree()) + '\n'
    );
    return 0;
}

int Trantorian::Drop(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vClient = *aCommand.getData<Client>();
    auto &vTrantorian = *vClient.mTrantorian;
    auto &vCell = Map::Instance()[vTrantorian.mPos];
    Item vItem = Item::fromName(aCommand.getArg<tbaricault::cli::Positional<std::string>>("object"));
    if (vTrantorian.mInventory.Remove(vItem))
    {
        vCell.GetItems().Add(vItem);
        Server::Instance().PushEvent(Command(Command::Pdr())
            .SetArg("n", vTrantorian.mId)
            .SetArg("i", vItem));
        Server::Instance().PushEvent(vTrantorian.Pin());
        Server::Instance().PushEvent(vCell.Bct());
        vClient.send(Response::Ok());
    }
    else
        vClient.send(Response::Ko());
    return 0;
}

int Trantorian::Fork(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vClient = *aCommand.getData<Client>();
    auto &vTrantorian = *vClient.mTrantorian;
    if (!vTrantorian.GetTeam().ReserveFork(vTrantorian.GetId()))
    {
        vClient.send(Response::Ko());
        return 0;
    }

    Server::Instance().PushEvent(Command(Command::Pfk())
        .SetArg("n", vTrantorian.mId));
    auto vCommand = Command::ForkEnd().GetCommand();
    vClient.PushCommand(vCommand.setData<Client>(&vClient));
    return 0;
}

int Trantorian::ForkEnd(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vClient = *aCommand.getData<Client>();
    auto &vTrantorian = *vClient.mTrantorian;
    if (!vTrantorian.GetTeam().CompleteFork(vTrantorian.GetId()))
    {
        vClient.send(Response::Ko());
        return 0;
    }

    Server::Instance().PushEvent(Egg::New(vTrantorian).Enw());
    vClient.send(Response::Ok());
    return 0;
}

int Trantorian::Incantation(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vClient = *aCommand.getData<Client>();
    auto &vTrantorian = *vClient.mTrantorian;
    if (vTrantorian.mLevel < 8)
    {
        auto vIncantation = std::make_shared<::Incantation>(vTrantorian);
        if (vIncantation->Check())
        {
            const auto &vIds = vIncantation->GetPlayers();
            for (auto vId : vIds)
            {
                const auto &vParticipant = Trantorian::mAll.at(vId);
                if (vParticipant->mClient && vParticipant->mClient->IsIncanting())
                {
                    vClient.send(Response::Ko());
                    return 0;
                }
            }
            if (!vIncantation->Begin())
            {
                vClient.send(Response::Ko());
                return 0;
            }
            Server::Instance().PushEvent(Command(Command::Pic())
                .SetArg("X", vTrantorian.mPos.x)
                .SetArg("Y", vTrantorian.mPos.y)
                .SetArg("L", vTrantorian.mLevel)
                .SetVarg("n", std::vector<int>(vIds.begin(), vIds.end())));
            for (auto vId : vIds)
            {
                const auto &vParticipant = Trantorian::mAll.at(vId);
                if (vParticipant->mClient)
                    vParticipant->mClient->SetIncanting(true);
            }
            vClient.SetPendingIncantation(std::move(vIncantation));
            auto vCommand = Command::IncantationEnd().GetCommand();
            vClient.PushCommand(vCommand.setData<Client>(&vClient));
            vClient.send(Response::Incantation());
            return 0;
        }
    }
    vClient.send(Response::Ko());
    return 0;
}

int Trantorian::IncantationEnd(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vClient = *aCommand.getData<Client>();
    auto &vTrantorian = *vClient.mTrantorian;
    auto vIncantation = vClient.GetPendingIncantation();
    vClient.SetPendingIncantation(nullptr);
    if (!vIncantation || !vIncantation->IsStarted())
    {
        Server::Instance().PushEvent(Command(Command::Pie())
            .SetArg("X", vTrantorian.mPos.x)
            .SetArg("Y", vTrantorian.mPos.y)
            .SetArg("R", 0));
        if (vIncantation)
            vIncantation->Cancel();
        vClient.send(Response::Ko());
        return 0;
    }

    Server::Instance().PushEvent(Command(Command::Pie())
        .SetArg("X", vTrantorian.mPos.x)
        .SetArg("Y", vTrantorian.mPos.y)
        .SetArg("R", 1));
    vIncantation->Apply();
    Team::CheckWin();
    return 0;
}

int Trantorian::Inventory(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vClient = *aCommand.getData<Client>();
    auto &vTrantorian = *vClient.mTrantorian;
    std::string vResult = "{";
    for (int i = Item::Min; i <= Item::Max; i++)
    {
        if (i != Item::Min)
            vResult += ", ";
        Item vItem(i);
        const int vCount = i == static_cast<int>(Item::Value::Food)
            ? vTrantorian.mLifeUnits
            : vTrantorian.mInventory.Count(vItem);
        vResult += vItem.toName() + ' ' + std::to_string(vCount);
    }
    vClient.send(Response(vResult + '}'));
    return 0;
}

int Trantorian::SurvivalStatus(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vClient = *aCommand.getData<Client>();
    vClient.send(Response(std::to_string(vClient.mTrantorian->GetLifeUnit())));
    return 0;
}

int Trantorian::Kick(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vClient = *aCommand.getData<Client>();
    auto &vTrantorian = *vClient.mTrantorian;
    std::set<int> vPlayers = Map::Instance()[vTrantorian.mPos].GetTrantorians();
    bool vKicked = false;
    for (auto vId : vPlayers)
    {
        if (vId != vTrantorian.mId)
        {
            Trantorian &vOther = *Trantorian::mAll.at(vId);
            vOther.Move(vTrantorian.mDirection);
            if (!vKicked)
                Server::Instance().PushEvent(vTrantorian.Pex());
            vKicked = true;
            Server::Instance().PushEvent(vOther.Ppo());
            if (vOther.mClient)
                vOther.mClient->send(Response::Move(GetBroadcastDirection(vOther, vTrantorian)));
        }
    }
    vClient.send(vKicked ? Response::Ok() : Response::Ko());
    return 0;
}

int Trantorian::Left(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vClient = *aCommand.getData<Client>();
    auto &vTrantorian = *vClient.mTrantorian;
    vTrantorian.mDirection = vTrantorian.mDirection.Left();
    Server::Instance().PushEvent(vTrantorian.Ppo());
    vClient.send(Response::Ok());
    return 0;
}

int Trantorian::Right(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vClient = *aCommand.getData<Client>();
    auto &vTrantorian = *vClient.mTrantorian;
    vTrantorian.mDirection = vTrantorian.mDirection.Right();
    Server::Instance().PushEvent(vTrantorian.Ppo());
    vClient.send(Response::Ok());
    return 0;
}

int Trantorian::See(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vClient = *aCommand.getData<Client>();
    auto &vTrantorian = *vClient.mTrantorian;
    std::string vResult = "{";
    bool vFirst = true;
    for (int i = 0; i <= vTrantorian.mLevel; i++)
    {
        for (int j = -i; j <= i; j++)
        {
            Cell &vCell = Map::Instance()[
                Map::Instance().Clamp(
                    vTrantorian.mPos +
                    vTrantorian.mDirection.Vector() * i +
                    vTrantorian.mDirection.Right().Vector() * j
                )
            ];
            if (!vFirst)
                vResult += ", ";
            bool vFirst2 = true;
            for (const auto &[vItem, vCount] : vCell.GetItems().All())
            {
                for (int k = 0; k < vCount; k++)
                {
                    if (!vFirst2)
                        vResult += ' ';
                    vResult += vItem.toName();
                    vFirst2 = false;
                }
            }
            for (auto vId : vCell.GetTrantorians())
            {
                if (vId != vTrantorian.mId)
                {
                    if (!vFirst2)
                        vResult += ' ';
                    vResult += "player";
                    vFirst2 = false;
                }
            }
            vFirst = false;
        }
    }
    vClient.send(Response(vResult + '}'));
    return 0;
}

int Trantorian::Take(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vClient = *aCommand.getData<Client>();
    auto &vTrantorian = *vClient.mTrantorian;
    auto &vCell = Map::Instance()[vTrantorian.mPos];
    Item vItem = Item::fromName(aCommand.getArg<tbaricault::cli::Positional<std::string>>("object"));
    if (vCell.GetItems().Remove(vItem))
    {
        if (vItem == Item(Item::Value::Food))
            vTrantorian.mLifeUnits += 126;
        else
            vTrantorian.mInventory.Add(vItem);
        Server::Instance().PushEvent(Command(Command::Pgt())
            .SetArg("n", vTrantorian.mId)
            .SetArg("i", vItem));
        Server::Instance().PushEvent(vTrantorian.Pin());
        Server::Instance().PushEvent(vCell.Bct());
        vClient.send(Response::Ok());
    }
    else
        vClient.send(Response::Ko());
    return 0;
}

int Trantorian::Pin(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vClient = *aCommand.getData<Client>();
    const int vId = aCommand.getArg<tbaricault::cli::Positional<int>>("n");
    if (!Trantorian::mAll.contains(vId))
    {
        vClient.send(Command(Command::Sbp()));
        return 0;
    }
    vClient.send(Trantorian::mAll.at(vId)->Pin());
    return 0;
}

int Trantorian::Plv(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vClient = *aCommand.getData<Client>();
    const int vId = aCommand.getArg<tbaricault::cli::Positional<int>>("n");
    if (!Trantorian::mAll.contains(vId))
    {
        vClient.send(Command(Command::Sbp()));
        return 0;
    }
    vClient.send(Trantorian::mAll.at(vId)->Plv());
    return 0;
}

int Trantorian::Ppo(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vClient = *aCommand.getData<Client>();
    const int vId = aCommand.getArg<tbaricault::cli::Positional<int>>("n");
    if (!Trantorian::mAll.contains(vId))
    {
        vClient.send(Command(Command::Sbp()));
        return 0;
    }
    vClient.send(Trantorian::mAll.at(vId)->Ppo());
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


bool Trantorian::IsFromEgg() const noexcept
{
    return this->mFromEgg;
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
        this->mClient->mTrantorian = nullptr;
        this->mClient->send(Response::Dead());
        this->mClient->Destroy();
    }
    Server::Instance().PushEvent(this->Pdi());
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

void Trantorian::Elevate()
{
    this->mLevel++;
    if (this->mLevel == 8)
        this->GetTeam().ReachMaxLevel();
    Server::Instance().PushEvent(this->Plv());
    this->mClient->send(Response::Level(this->mLevel));
    return;
}

void Trantorian::Run(int aTime)
{
    while (aTime)
    {
        int vUsed = std::min(this->mLifeUnits, aTime);
        aTime -= vUsed;
        this->mLifeUnits -= vUsed;
        if (this->mLifeUnits == 0)
        {
            this->Destroy();
            break;
        }
    }
    return;
}

Command Trantorian::Pdi() const
{
    return Command(Command::Pdi())
        .SetArg("n", this->mId);
}

Command Trantorian::Pex() const
{
    return Command(Command::Pex())
        .SetArg("n", this->mId);
}

Command Trantorian::Pin() const
{
    std::vector<int> vItems;
    for (int i = Item::Min; i <= Item::Max; i++)
        vItems.push_back(this->mInventory.Count(i));
    return Command(Command::Pin())
        .SetArg("n", this->mId)
        .SetArg("X", this->mPos.x)
        .SetArg("Y", this->mPos.y)
        .SetVarg("q", vItems);
}

Command Trantorian::Plv() const
{
    return Command(Command::Plv())
        .SetArg("n", this->mId)
        .SetArg("L", this->mLevel);
}

Command Trantorian::Pnw() const
{
    return Command(Command::Pnw())
        .SetArg("n", this->mId)
        .SetArg("X", this->mPos.x)
        .SetArg("Y", this->mPos.y)
        .SetArg("O", this->mDirection)
        .SetArg("L", this->mLevel)
        .SetArg("N", this->mTeam);
}

Command Trantorian::Ppo() const
{
    return Command(Command::Ppo())
        .SetArg("n", this->mId)
        .SetArg("X", this->mPos.x)
        .SetArg("Y", this->mPos.y)
        .SetArg("O", this->mDirection);
}
