#pragma once

#include <tbaricault/math.hpp>
#include <vector>

#include "Cell.hpp"


class Map final
{
    private :
        tbaricault::math::Vector2<int> mSize;
        std::vector<std::vector<Cell>> mData;

    public :
        Map() = default;
        Map(const Map &) = delete;
        Map(Map &&aOther) noexcept;
        Map(const tbaricault::math::Vector2<int> &aSize);

        ~Map() noexcept = default;

        Map &operator=(const Map &) = delete;
        Map &operator=(Map &&aOther) noexcept;
};
