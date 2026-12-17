#include <stdexcept>

#include "../network/Client.hpp"
#include "../network/Server.hpp"
#include "Egg.hpp"
#include "Team.hpp"
#include "Trantorian.hpp"


Team::Team(std::string aName, int aLimit)
    : mName(std::move(aName))
    , mLimit(aLimit)
{
    if (aName == "GRAPHIC")
        throw std::runtime_error("team cannot be named 'GRAPHIC'");
    return;
}


std::unordered_map<std::string, std::unique_ptr<Team>> Team::mAll = {};

Team &Team::New(const std::string &aName, int aLimit)
{
    if (Team::mAll.contains(aName))
        throw std::runtime_error("duplicated team name '" + aName + "'");
    Team::mAll[aName] = std::make_unique<Team>(aName, aLimit);
    return *Team::mAll.at(aName);
}

void Team::CheckWin()
{
    for (const auto &[_, vTeam] : Team::mAll)
    {
        if (vTeam->HasWin())
        {
            Server::Instance().PushEvent(Command(Command::Seg())
                .SetArg("N", vTeam->mName));
            Server::Interrupt();
            break;
        }
    }
}

int Team::Tna(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vClient = *aCommand.getData<Client>();
    for (const auto &[_, vTeam] : Team::mAll)
        vClient.send(vTeam->Tna());
    return 0;
}

int Team::Status(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vClient = *aCommand.getData<Client>();
    vClient.send(vClient.mTrantorian->GetTeam().GetStatus());
    return 0;
}

bool Team::HasWin() const noexcept
{
    return this->mVictoryPoints >= 6;
}

const std::string &Team::GetName() const noexcept
{
    return this->mName;
}

int Team::GetFree() const noexcept
{
    return mLimit - static_cast<int>(this->mTrantorians.size());
}

std::string Team::GetStatus() const
{
    return std::to_string(this->mTrantorians.size()) + ' ' +
        std::to_string(this->mEggs.size()) + ' ' +
        std::to_string(this->mForkReservations.size()) + ' ' +
        std::to_string(this->GetFree()) + '\n';
}

Trantorian &Team::GetTrantorian() const
{
    for (auto vId : this->mEggs)
    {
        Egg &vEgg = *Egg::mAll.at(vId);
        if (vEgg.IsHatched())
            return Trantorian::New(vEgg);
    }
    if (static_cast<int>(this->mTrantorians.size()) == this->mLimit)
        throw std::runtime_error("team is full");
    return Trantorian::New(this->mName);
}

bool Team::ReserveFork(int aTrantorianId)
{
    if (!this->mEggs.empty() || !this->mForkReservations.empty())
        return false;
    return this->mForkReservations.insert(aTrantorianId).second;
}

bool Team::CompleteFork(int aTrantorianId) noexcept
{
    return this->mForkReservations.erase(aTrantorianId) > 0;
}

void Team::Register(Egg &aEgg)
{
    this->mEggs.insert(aEgg.GetId());
    return;
}

void Team::Register(Trantorian &aTrantorian)
{
    if (aTrantorian.IsFromEgg())
        this->mLimit++;
    this->mTrantorians.insert(aTrantorian.GetId());
    return;
}

void Team::Unregister(Egg &aEgg)
{
    this->mEggs.erase(aEgg.GetId());
    return;
}

void Team::Unregister(Trantorian &aTrantorian)
{
    this->mForkReservations.erase(aTrantorian.GetId());
    this->mTrantorians.erase(aTrantorian.GetId());
    if (aTrantorian.IsFromEgg())
        this->mLimit--;
    return;
}

void Team::ReachMaxLevel() noexcept
{
    this->mVictoryPoints++;
    return;
}

Command Team::Tna() const
{
    return Command(Command::Tna())
        .SetArg("N", this->mName);
}
