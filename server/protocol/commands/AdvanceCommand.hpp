#pragma once

#include <tbaricault/cli.hpp>

#include "../../game/Game.hpp"
#include "../../game/Trantorian.hpp"
#include "AiCommand.hpp"


class AdvanceCommand
    : public AiCommand
{
    public :
        using AiCommand::AiCommand;

        AdvanceCommand() = delete;
        AdvanceCommand(const AdvanceCommand &aOther) noexcept = default;
        AdvanceCommand(AdvanceCommand &&aOther) noexcept = default;

        virtual ~AdvanceCommand() = default;

        AdvanceCommand &operator=(const AdvanceCommand &aOther) noexcept = default;
        AdvanceCommand &operator=(AdvanceCommand &&aOther) noexcept = default;

        static std::unique_ptr<AiCommand> NewInstance(tbaricault::cli::Command & aCommand);
        static const tbaricault::cli::Command &GetCli();

        virtual Response Execute(Game &aGame, Trantorian &aTrantorian, std::queue<Event>& aEvents) override;
};
