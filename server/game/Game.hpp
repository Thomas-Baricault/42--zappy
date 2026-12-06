#pragma once

#include <memory>
#include <random>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

#include "Map.hpp"
#include "Trantorian.hpp"


class Game
{
    private :
        std::mt19937 mRand;
        std::set<std::string> mTeams;
        Map mMap;
        std::unordered_map<int, std::shared_ptr<Trantorian>> mTrantorians;

    public :

        Game() noexcept = default;
        Game(const Game &) = delete;
        Game(Game &&aOther) noexcept = default;
        Game(const std::vector<std::string> &aTeams, const tbaricault::math::Vector2<int> &aSize);

        ~Game() noexcept = default;

        Game &operator=(const Game &) = delete;
        Game &operator=(Game &&aOther) noexcept = default;

        const std::set<std::string> &GetTeams() const noexcept;
        Map &GetMap() noexcept;
        const std::unordered_map<int, std::shared_ptr<Trantorian>> &GetTrantorians() const noexcept;
        std::shared_ptr<Trantorian> GetTrantorian(int aId) const noexcept;

        void Register(std::shared_ptr<Trantorian> aTrantorian);
        void Unregister(int aId);

        int RandInt(int aMin, int aMax);
};
