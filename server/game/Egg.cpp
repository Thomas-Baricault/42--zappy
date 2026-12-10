#include "../network/Server.hpp"
#include "Egg.hpp"
#include "Team.hpp"
#include "Trantorian.hpp"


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


bool Egg::IsHatched() const noexcept
{
    return this->mHatched;
}

int Egg::GetId() const noexcept
{
    return this->mId;
}

Team &Egg::GetTeam() const
{
    return *Team::mAll.at(this->mTeam);
}

const tbaricault::math::Vector2<int> &Egg::GetPos() const noexcept
{
    return this->mPos;
}

void Egg::Destroy()
{
    this->GetTeam().Unregister(*this);
    Egg::mAll.erase(this->mId);
    return;
}

void Egg::Run(int aTime)
{
    while (aTime)
    {
        int vUsed = std::min(this->mRemaining, aTime);
        aTime -= vUsed;
        this->mRemaining -= vUsed;
        if (this->mRemaining == 0)
        {
            if (this->mHatched)
            {
                this->Destroy();
            }
            else
            {
                this->mHatched = true;
                this->mRemaining = 1260;
            }
        }
    }
    return;
}

void Egg::Ebo()
{
    Server::Instance().PushEvent(
        Command(Command::Ebo())
            .SetArg("e", this->mId)
    );
    return;
}
