#pragma once

#include <set>
#include <string>
#include <vector>

#include "Map.hpp"


class Game
{
    public :
        std::set<std::string> mTeams;
        Map mMap;

        Game(const std::vector<std::string> &aTeams);
};
