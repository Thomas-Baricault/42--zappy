#include "Game.hpp"


Game::Game(const std::vector<std::string> &aTeams, const tbaricault::math::Vector2<int> &aSize)
    : mRand(std::random_device{}())
    , mMap(aSize)
{
    if (aTeams.empty())
        throw std::runtime_error("there must be at least one team");
    for (const auto &vTeam : aTeams)
    {
        if (this->mTeams.contains(vTeam))
            throw std::runtime_error("team names have to be distinct");
        // TODO check valid team name
        this->mTeams.insert(vTeam);
    }
    return;
}


const std::set<std::string> &Game::GetTeams() const noexcept
{
    return this->mTeams;
}

Map &Game::GetMap() noexcept
{
    return this->mMap;
}

const std::unordered_map<int, std::shared_ptr<Trantorian>> &Game::GetTrantorians() const noexcept
{
    return this->mTrantorians;
}

std::shared_ptr<Trantorian> Game::GetTrantorian(int aId) const noexcept
{
    if (this->mTrantorians.contains(aId))
        return this->mTrantorians.at(aId);
    else
        return nullptr;
}

void Game::Register(std::shared_ptr<Trantorian> aTrantorian)
{
    this->mTrantorians[(*aTrantorian).GetId()] = aTrantorian;
    return;
}

void Game::Unregister(int aId)
{
    this->mTrantorians.erase(aId);
    return;
}

int Game::RandInt(int aMin, int aMax)
{
    return std::uniform_int_distribution<>(aMin, aMax)(this->mRand);
}
