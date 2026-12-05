#include "Game.hpp"
#include "Item.hpp"
#include "Trantorian.hpp"


Trantorian::Trantorian(Game &aGame, int aId, std::string aTeam) noexcept
    : mGame(aGame)
    , mId(aId)
    , mTeam(std::move(aTeam))
    , mDirection(aGame.RandInt(0, 3))
{
    const auto &vSize = aGame.GetMap().GetSize();
    this->mPos.x = aGame.RandInt(0, vSize.x - 1);
    this->mPos.y = aGame.RandInt(0, vSize.y - 1);
    return;
}

Trantorian::~Trantorian()
{
    this->mGame.Unregister(this->mId);
    return;
}


int Trantorian::GetId() const noexcept
{
    return this->mId;
}

int Trantorian::GetLevel() const noexcept
{
    return this->mLevel;
}

tbaricault::math::Vector2<int> Trantorian::GetPos() const noexcept
{
    return this->mPos;
}

Direction Trantorian::GetDirection() const noexcept
{
    return this->mDirection;
}

const Inventory &Trantorian::GetInventory() const noexcept
{
    return this->mInventory;
}

View Trantorian::GetView() const
{
    return View(this->mGame.GetMap(), *this);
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
    this->mGame.GetMap()[this->mPos].GetTrantorians().erase(this->mId);
    this->mPos += this->mDirection.Vector();
    this->mPos = this->mGame.GetMap().Clamp(this->mPos);
    this->mGame.GetMap()[this->mPos].GetTrantorians().insert(this->mId);
    return;
}

bool Trantorian::Take(const std::string &aItem)
{
    try
    {
        Item vItem(aItem);
        if (!this->mGame.GetMap()[this->mPos].GetItems().Remove(vItem))
            return false;
        this->mInventory.Add(vItem);
        return true;
    }
    catch(const std::runtime_error &)
    {
        return false;
    }
    
}

bool Trantorian::Drop(const std::string &aItem)
{
    try
    {
        Item vItem(aItem);
        if (!this->mInventory.Remove(vItem))
            return false;
        this->mGame.GetMap()[this->mPos].GetItems().Add(vItem);
        return true;
    }
    catch(const std::runtime_error &)
    {
        return false;
    }
}
