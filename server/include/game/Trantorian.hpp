#pragma once


#include <string>
#include <unordered_map>

#include "Direction.hpp"
#include "Item.hpp"


namespace game
{

class Trantorian final
{

    public :
        Trantorian() = default;
        Trantorian(const Trantorian &) = delete;
        Trantorian(Trantorian &&aOther) noexcept = default;
        Trantorian(int aTeam) noexcept;

        ~Trantorian() noexcept = default;

        Trantorian &operator=(const Trantorian &) = delete;
        Trantorian &operator=(Trantorian &&aOther) noexcept = default;


    private :
        std::string mTeam;
        Direction mDirection = Direction::East;
        std::unordered_map<Item, int> mInventory;

        // 1 food = survive 126 time units
        int mFood = 10;
};

}  // namespace game
