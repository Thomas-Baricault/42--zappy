#include "Game.hpp"
#include "Trantorian.hpp"


Trantorian::Trantorian(Game &aGame, std::string aTeam) noexcept
    : mGame(aGame)
    , mTeam(std::move(aTeam))
    , mDirection(aGame.RandInt(0, 3))
{
    const auto &vSize = aGame.mMap.GetSize();
    this->mPos.x = aGame.RandInt(0, vSize.x - 1);
    this->mPos.y = aGame.RandInt(0, vSize.y - 1);
    return;
}


tbaricault::math::Vector2<int> Trantorian::GetPos() const noexcept
{
    return this->mPos;
}

void Trantorian::Left() noexcept
{
    this->mDirection = this->mDirection.Left();
    return;
}

void Trantorian::Right() noexcept
{
    this->mDirection = this->mDirection.Right();
    return;
}

void Trantorian::Advance() noexcept
{
    this->mPos += this->mDirection.Vector();
    this->mPos = this->mGame.mMap.Clamp(this->mPos);
    return;
}
