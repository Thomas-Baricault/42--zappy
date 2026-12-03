#include "Game.hpp"


Game::Game(const std::vector<std::string> &aTeams)
{
    for (const auto &vTeam : aTeams)
    {
        if (this->mTeams.contains(vTeam))
            throw std::runtime_error("team names have to be distinct");
        // TODO check valid team name
        this->mTeams.insert(vTeam);
    }
    return;
}
