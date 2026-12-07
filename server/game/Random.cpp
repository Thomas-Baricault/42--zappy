#include "Random.hpp"


Random::Random() noexcept
    : mRand(std::random_device{}())
{
    return;
}


Random &Random::Instance()
{
    static Random aInstance;
    return aInstance;
}

int Random::RandInt(int aMin, int aMax)
{
    return std::uniform_int_distribution<>(aMin, aMax)(this->mRand);
}
