#pragma once

#include <memory>
#include <tbaricault/math.hpp>
#include <unordered_map>


class Team;


class Egg
{
    private :
        int mId = 0;
        std::string mTeam;
        tbaricault::math::Vector2<int> mPos;
        bool mHatched = false;
        int mRemaining = 600;

    public :
        static std::unordered_map<int, std::unique_ptr<Egg>> mAll;

        static Egg &New(const std::string &aTeam, const tbaricault::math::Vector2<int> &aPos);

        Egg() = delete;
        Egg(const Egg &) = delete;
        Egg(Egg &&aOther) noexcept = default;
        Egg(std::string aTeam, tbaricault::math::Vector2<int> aPos);

        ~Egg() noexcept = default;

        Egg &operator=(const Egg &) = delete;
        Egg &operator=(Egg &&) = delete;

        bool IsHatched() const noexcept;

        int GetId() const noexcept;
        Team &GetTeam() const;
        const tbaricault::math::Vector2<int> &GetPos() const noexcept;

        void Destroy();

        void Run(int aTime);

        void Ebo();
};
