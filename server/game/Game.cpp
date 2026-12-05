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


int Game::RandInt(int aMin, int aMax)
{
    return std::uniform_int_distribution<>(aMin, aMax)(this->mRand);
}
