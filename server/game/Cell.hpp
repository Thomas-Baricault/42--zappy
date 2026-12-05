#pragma once

#include <list>

#include "Item.hpp"
#include "Trantorian.hpp"


class Cell final
{

    private :
        std::list<Item> mItems;
        std::list<Trantorian *> mTrantorians;
};
