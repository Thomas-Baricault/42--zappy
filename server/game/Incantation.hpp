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
        int mRequiredPlayers;
        std::set<int> mParticipants;
        std::unordered_map<Item, int> mNeeds;
        bool mStarted = false;

    public :
        Incantation() = delete;
        Incantation(const Incantation &aOther) noexcept = default;
        Incantation(Incantation &&aOther) noexcept = default;
        Incantation(const Trantorian &aTrantorian);

        ~Incantation() noexcept = default;

        Incantation &operator=(const Incantation &aOther) noexcept = default;
        Incantation &operator=(Incantation &&aOther) noexcept = default;

        const std::set<int> &GetPlayers() const noexcept;

        bool Check() const noexcept;
        bool Begin();
        bool IsStarted() const noexcept;
        void Apply();
        void Cancel();
};
