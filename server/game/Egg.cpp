#include "../network/Server.hpp"
#include "Egg.hpp"
#include "Team.hpp"
#include "Trantorian.hpp"


std::unordered_map<int, std::unique_ptr<Egg>> Egg::mAll = {};

Egg &Egg::New(const Trantorian &aTrantorian)
{
    auto vPtr = std::make_unique<Egg>(aTrantorian);
    int vId = vPtr->mId;
    Egg::mAll[vId] = std::move(vPtr);
    Egg &vEgg = *Egg::mAll[vId];
    vEgg.GetTeam().Register(vEgg);
    return vEgg;
}


Egg::Egg(const Trantorian &aTrantorian)
    : mFrom(aTrantorian.GetId())
    , mTeam(aTrantorian.GetTeam().GetName())
    , mPos(aTrantorian.GetPos())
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
                Server::Instance().PushEvent(this->Edi());
                this->Destroy();
            }
            else
            {
                Server::Instance().PushEvent(this->Eht());
                this->mHatched = true;
                this->mRemaining = 1260;
            }
        }
    }
    return;
}

Command Egg::Ebo() const
{
    return Command(Command::Ebo())
        .SetArg("e", this->mId);
}

Command Egg::Edi() const
{
    return Command(Command::Edi())
        .SetArg("e", this->mId);
}

Command Egg::Eht() const
{
    return Command(Command::Eht())
        .SetArg("e", this->mId);
}

Command Egg::Enw() const
{
    return Command(Command::Enw())
        .SetArg("e", this->mId)
        .SetArg("n", this->mFrom)
        .SetArg("X", this->mPos.x)
        .SetArg("Y", this->mPos.y);
}
