#include <stdexcept>

#include "../network/Client.hpp"
#include "../protocol/Command.hpp"
#include "Egg.hpp"
#include "Team.hpp"
#include "Trantorian.hpp"


Team::Team(std::string aName, int aLimit) noexcept
    : mName(std::move(aName))
    , mLimit(aLimit)
{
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

int Team::Tna(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    auto &vClient = *aCommand.getData<Client>();
    for (const auto &[vName, _] : Team::mAll)
    {
        vClient.send(
            Command(Command::Tna())
                .SetArg<tbaricault::cli::Positional<std::string>, std::string>("N", vName)
        );
    }
    return 0;
}

const std::string &Team::GetName() const noexcept
{
    return this->mName;
}

int Team::GetFree() const noexcept
{
    return mLimit - static_cast<int>(this->mTrantorians.size());
}

Trantorian &Team::GetTrantorian() const
{
    for (auto vId : this->mTrantorians)
    {
        Trantorian &vTrantorian = *Trantorian::mAll.at(vId);
        if (vTrantorian.mClient == nullptr)
            return vTrantorian;
    }
    if (static_cast<int>(this->mTrantorians.size()) == this->mLimit)
        throw std::runtime_error("team is full");
    return Trantorian::New(this->mName);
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
    this->mTrantorians.erase(aTrantorian.GetId());
    if (aTrantorian.IsFromEgg())
        this->mLimit--;
    return;
}
