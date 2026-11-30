#pragma once


#include <string>

#include "Game.hpp"
#include "Trantorian.hpp"


namespace protocol::commands
{

    class Command
    {

        public:

            virtual operator std::string() const = 0;

            virtual void execute(Game &aGame, Trantorian &aTrantorian) = 0;


        protected:

            int delay;


            virtual std::string getName() = 0;

    };

}
