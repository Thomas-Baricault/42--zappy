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
        Map() noexcept = default;
        Map(const Map &) = delete;
        Map(Map &&aOther) noexcept;
        Map(const tbaricault::math::Vector2<int> &aSize);

        ~Map() noexcept = default;

        Map &operator=(const Map &) = delete;
        Map &operator=(Map &&aOther) noexcept;

        const Cell& operator[](const tbaricault::math::Vector2<int> &aPos) const;
        Cell& operator[](const tbaricault::math::Vector2<int> &aPos);

        const tbaricault::math::Vector2<int> &GetSize() const noexcept;

        tbaricault::math::Vector2<int> Clamp(tbaricault::math::Vector2<int> aPos) const noexcept;
};
