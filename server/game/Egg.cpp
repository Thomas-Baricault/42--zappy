#include "Egg.hpp"


std::unordered_map<int, std::unique_ptr<Egg>> Egg::mAll = {};

Egg &Egg::New(const std::string &aTeam, const tbaricault::math::Vector2<int> &aPos)
{
    auto vPtr = std::make_unique<Egg>(aTeam, aPos);
    int vId = vPtr->mId;
    Egg::mAll[vId] = std::move(vPtr);
    return *Egg::mAll[vId];
}


Egg::Egg(std::string aTeam, tbaricault::math::Vector2<int> aPos)
    : mTeam(std::move(aTeam))
    , mPos(std::move(aPos))
{
    while (Egg::mAll.contains(this->mId))
        this->mId++;
    return;
}
