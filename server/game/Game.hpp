#pragma once

#include <random>
#include <set>
#include <string>
#include <vector>

#include "Map.hpp"


class Game
{
    public :
        std::mt19937 mRand;
        std::set<std::string> mTeams;
        Map mMap;

        Game() noexcept = default;
        Game(const Game &) = delete;
        Game(Game &&aOther) noexcept = default;
        Game(const std::vector<std::string> &aTeams, const tbaricault::math::Vector2<int> &aSize);

        ~Game() noexcept = default;

        Game &operator=(const Game &) = delete;
        Game &operator=(Game &&aOther) noexcept = default;

        int RandInt(int aMin, int aMax);
};
