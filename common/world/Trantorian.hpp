#pragma once

#include "Direction.hpp"


class Trantorian final
{
    private :
        int mTeam;
        Direction mDirection = Direction::East;
        // 1 food = survive 126 time units
        int mFood = 0;

    public :
        Trantorian() = delete;
        Trantorian(Trantorian &&aOther) noexcept = default;
        Trantorian(int aTeam) noexcept;
        ~Trantorian() noexcept = default;


        Trantorian &operator=(Trantorian &&aOther) noexcept = default;
};
