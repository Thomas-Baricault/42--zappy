#pragma once

#include <memory>
#include <tbaricault/math.hpp>
#include <unordered_map>


class Egg
{
    private :
        int mId = 0;
        std::string mTeam;
        tbaricault::math::Vector2<int> mPos;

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
};
