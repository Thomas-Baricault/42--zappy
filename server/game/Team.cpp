#include <stdexcept>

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

const std::string &Team::GetName() const noexcept
{
    return this->mName;
}

int Team::GetFree() const noexcept
{
    return mLimit - static_cast<int>(this->mTrantorians.size());
}

void Team::IncreaseLimit() noexcept
{
    this->mLimit++;
    return;
}

void Team::DecreaseLimit() noexcept
{
    this->mLimit--;
    return;
}

void Team::Register(Egg &aEgg)
{
    if (static_cast<int>(this->mEggs.size()) == this->mLimit)
        throw std::runtime_error("team is full");
    this->mTrantorians.insert(aTrantorian.GetId());
    return;
}

void Team::Register(Trantorian &aTrantorian)
{
    if (static_cast<int>(this->mTrantorians.size()) == this->mLimit)
        throw std::runtime_error("team is full");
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
    return;
}
