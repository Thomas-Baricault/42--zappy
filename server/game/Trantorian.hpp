#pragma once

#include <memory>
#include <string>
#include <tbaricault/math.hpp>
#include <unordered_map>

#include "Direction.hpp"
#include "Inventory.hpp"
// #include "View.hpp"


class Trantorian final
{
    private :
        std::string mTeam;
        int mId;
        int mLifeUnits = 1260;
        int mLevel = 1;
        tbaricault::math::Vector2<int> mPos;
        Direction mDirection;
        Inventory mInventory;

    public:
        static std::unordered_map<int, std::shared_ptr<Trantorian>> mAll;

        static std::shared_ptr<Trantorian> New(const std::string &aTeam);

        Trantorian() = delete;
        Trantorian(const Trantorian &) = delete;
        Trantorian(Trantorian &&aOther) noexcept = default;
        Trantorian(std::string aTeam) noexcept;

        ~Trantorian() noexcept = default;

        Trantorian &operator=(const Trantorian &) = delete;
        Trantorian &operator=(Trantorian &&) = delete;

        const std::string &GetTeam() const noexcept;
        int GetId() const noexcept;
        int GetLifeUnit() const noexcept;
        int GetLevel() const noexcept;
        tbaricault::math::Vector2<int> GetPos() const noexcept;
        Direction GetDirection() const noexcept;
        const Inventory &GetInventory() const noexcept;
        // View GetView() const;

        bool Run(int aValue) noexcept;

        // void Left() noexcept;
        // void Right() noexcept;
        // void Advance() noexcept;
        // bool Take(const std::string &aItem);
        // bool Drop(const std::string &aItem);
        // void Kick();
        // void Move(Direction aDirection, bool aNotify = false);
        // void Broadcast(const std::string &aMessage);
};
