#pragma once

#include <random>


class Random final
{
    private :
        std::mt19937 mRand;

        Random() noexcept;

    public :
        static Random &Instance();

        Random(const Random &) = delete;
        Random(Random &&aOther) noexcept = default;

        ~Random() noexcept = default;

        Random &operator=(const Random &) = delete;
        Random &operator=(Random &&) = delete;

        int RandInt(int aMin, int aMax);
};
