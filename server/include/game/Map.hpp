#pragma once


#include <list>
#include <tbaricault/math.hpp>
#include <vector>

#include "Item.hpp"
#include "Trantorian.hpp"


namespace game
{

    class Map final
    {

        public:

            class Cell
            {

                private:

                    std::list<Item> mItems;
                    std::list<Trantorian *> mTrantorians;

            };


            Map() = default;
            Map(const Map &) = delete;
            Map(Map &&aOther) noexcept;
            Map(const tbaricault::math::Vector2<int> &aSize);

            ~Map() noexcept = default;

            Map &operator=(const Map &) = delete;
            Map &operator=(Map &&aOther) noexcept;


        private:

            tbaricault::math::Vector2<int> mSize;
            std::vector<std::vector<Cell>> mData;

    };

}
