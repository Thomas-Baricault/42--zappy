#pragma once

#include <tbaricault/cli.hpp>

#include "../../game/Game.hpp"
#include "../../game/Trantorian.hpp"
#include "AiCommand.hpp"


class AdvanceCommand
    : public AiCommand
{
    public :
        static std::unique_ptr<AiCommand> NewInstance(tbaricault::cli::Command & aCommand);
        static tbaricault::cli::Command &GetCli();

        virtual void Execute(Game &aGame, Trantorian &aTrantorian) override;
};
