#pragma once

#include <string>
#include <tbaricault/math.hpp>
#include <unordered_map>

#include "Direction.hpp"
#include "Item.hpp"


class Game;


class Trantorian final
{
    private :
        Game &mGame;
        std::string mTeam;
        int mLevel = 0;
        tbaricault::math::Vector2<int> mPos;
        Direction mDirection;
        std::unordered_map<Item, int> mInventory;
        // 1 food = survive 126 time units
        int mFood = 10;

    public :
        Trantorian() = delete;
        Trantorian(const Trantorian &) = delete;
        Trantorian(Trantorian &&aOther) noexcept = default;
        Trantorian(Game &aGame, std::string aTeam) noexcept;

        ~Trantorian() noexcept = default;

        Trantorian &operator=(const Trantorian &) = delete;
        Trantorian &operator=(Trantorian &&aOther) noexcept = default;

        tbaricault::math::Vector2<int> GetPos() const noexcept;

        void Left() noexcept;
        void Right() noexcept;
        void Advance() noexcept;
};
