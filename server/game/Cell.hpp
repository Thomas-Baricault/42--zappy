#pragma once

#include <set>

#include "Inventory.hpp"


class Trantorian;


class Cell final
{

    private :
        Inventory mItems;
        std::set<int> mTrantorians;

    public :
        Cell() noexcept = default;
        Cell(const Cell &aOther) = default;
        Cell(Cell &&aOther) noexcept = default;

        ~Cell() noexcept = default;

        Cell &operator=(const Cell &aOther) = default;
        Cell &operator=(Cell &&aOther) noexcept = default;

        Inventory &GetItems() noexcept;
        std::set<int> &GetTrantorians() noexcept;
};
