#pragma once

#include <string>
#include <vector>

#include "Map.hpp"


class Trantorian;


class View
{
    private :
        std::vector<std::vector<std::string>> mData;

    public :
        View() = delete;
        View(const View &aOther) = default;
        View(View &&aOther) noexcept = default;
        View(Map &aMap, const Trantorian &aTrantorian);

        ~View() noexcept = default;

        View &operator=(const View &aOther) = default;
        View &operator=(View &&aOther) noexcept = default;

        operator std::string() const;
};
