#pragma once

#include <memory>
#include <tbaricault/math.hpp>
#include <unordered_map>

#include "../protocol/Command.hpp"


class Team;
class Trantorian;


class Egg
{
    private :
        int mId = 0;
        int mFrom;
        std::string mTeam;
        tbaricault::math::Vector2<int> mPos;
        bool mHatched = false;
        int mRemaining = 600;

    public :
        static std::unordered_map<int, std::unique_ptr<Egg>> mAll;

        static Egg &New(const Trantorian &aTrantorian);

        Egg() = delete;
        Egg(const Egg &) = delete;
        Egg(Egg &&aOther) noexcept = default;
        Egg(const Trantorian &aTrantorian);

        ~Egg() noexcept = default;

        Egg &operator=(const Egg &) = delete;
        Egg &operator=(Egg &&) = delete;

        bool IsHatched() const noexcept;

        int GetId() const noexcept;
        Team &GetTeam() const;
        const tbaricault::math::Vector2<int> &GetPos() const noexcept;

        void Destroy();

        void Run(int aTime);

        Command Ebo() const;
        Command Edi() const;
        Command Eht() const;
        Command Enw() const;
};
