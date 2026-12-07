#include <stdexcept>

#include "Team.hpp"


Team::Team(std::string aName, int aLimit) noexcept
    : mName(std::move(aName))
    , mLimit(aLimit)
{
    return;
}


std::unordered_map<std::string, std::shared_ptr<Team>> Team::mAll = {};

std::shared_ptr<Team> Team::New(const std::string &aName, int aLimit)
{
    if (Team::mAll.contains(aName))
        throw std::runtime_error("duplicated team name '" + aName + "'");
    auto vPtr = std::make_shared<Team>(aName, aLimit);
    Team::mAll[aName] = vPtr;
    return vPtr;
}

int Team::GetFree() const noexcept
{
    return mLimit - static_cast<int>(this->mTrantorians.size());
}

std::shared_ptr<Trantorian> Team::Register()
{
    if (static_cast<int>(this->mTrantorians.size()) == this->mLimit)
        throw std::runtime_error("team is full");
    std::shared_ptr<Trantorian> vTrantorian = Trantorian::New(this->mName);
    this->mTrantorians.insert(vTrantorian->GetId());
    return vTrantorian;
}

void Team::Unregister(int aId)
{
    this->mTrantorians.erase(aId);
    return;
}
