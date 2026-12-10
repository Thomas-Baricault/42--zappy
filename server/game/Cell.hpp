#pragma once

#include <set>
#include <string>
#include <tbaricault/math.hpp>

#include "../protocol/Command.hpp"
#include "Inventory.hpp"


class Trantorian;


class Cell final
{

    private :
        tbaricault::math::Vector2<int> mPos;
        Inventory mItems;
        std::set<int> mTrantorians;

    public :
        Cell() = delete;
        Cell(const Cell &aOther) = default;
        Cell(Cell &&aOther) noexcept = default;
        Cell(tbaricault::math::Vector2<int> aPos) noexcept;

        ~Cell() noexcept = default;

        Cell &operator=(const Cell &aOther) = default;
        Cell &operator=(Cell &&aOther) noexcept = default;

        const tbaricault::math::Vector2<int> &GetPos() const noexcept;
        Inventory &GetItems() noexcept;
        std::set<int> &GetTrantorians() noexcept;

        void Merge(Cell &aOther);

        Command Bct() const;
};
