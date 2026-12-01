#pragma once


#include <string>

#include "game/Game.hpp"
#include "game/Trantorian.hpp"


namespace protocol::commands
{

class Command
{

    public :
        virtual operator std::string() const = 0;

        virtual void execute(game::Game &aGame, game::Trantorian &aTrantorian) = 0;


    protected :
        int delay;


        virtual std::string getName() = 0;
};

}  // namespace protocol::commands
