#pragma once

#include <string>
#include <tbaricault/math.hpp>

#include "Direction.hpp"
#include "Inventory.hpp"
#include "View.hpp"


class Client;
class Game;


class Trantorian final
{
    private :
        Client &mClient;
        Game &mGame;
        int mId;
        std::string mTeam;
        int mLevel = 1;
        tbaricault::math::Vector2<int> mPos;
        Direction mDirection;
        Inventory mInventory;
        // 1 food = survive 126 time units
        int mFood = 10;

    public :
        Trantorian() = delete;
        Trantorian(const Trantorian &) = delete;
        Trantorian(Trantorian &&aOther) noexcept = default;
        Trantorian(Client &aClient, Game &aGame, int aId, std::string aTeam) noexcept;

        ~Trantorian();

        Trantorian &operator=(const Trantorian &) = delete;
        Trantorian &operator=(Trantorian &&aOther) noexcept = default;

        int GetId() const noexcept;
        int GetLevel() const noexcept;
        tbaricault::math::Vector2<int> GetPos() const noexcept;
        Direction GetDirection() const noexcept;
        const Inventory &GetInventory() const noexcept;
        View GetView() const;

        void Left() noexcept;
        void Right() noexcept;
        void Advance() noexcept;
        bool Take(const std::string &aItem);
        bool Drop(const std::string &aItem);
        void Kick();
        void Move(Direction aDirection, bool aNotify = false);
        void Broadcast(const std::string &aMessage);
};
