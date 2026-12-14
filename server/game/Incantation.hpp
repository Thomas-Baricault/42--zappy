#pragma once

#include <set>
#include <tbaricault/math.hpp>
#include <unordered_map>

#include "Item.hpp"


class Trantorian;


class Incantation
{
    private :
        tbaricault::math::Vector2<int> mPos;
        int mLevel;
        int mPlayers;
        std::unordered_map<Item, int> mNeeds;

    public :
        Incantation() = delete;
        Incantation(const Incantation &aOther) noexcept = default;
        Incantation(Incantation &&aOther) noexcept = default;
        Incantation(const Trantorian &aTrantorian);

        ~Incantation() noexcept = default;

        Incantation &operator=(const Incantation &aOther) noexcept = default;
        Incantation &operator=(Incantation &&aOther) noexcept = default;

        std::set<int> GetPlayers() const;

        bool Check() const noexcept;
        void Apply() const;
};
