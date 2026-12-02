#pragma once

#include <tbaricault/cli.hpp>

// #include "../../game/Game.hpp"
// #include "../../game/Trantorian.hpp"
#include "Command.hpp"


class AdvanceCommand
    : public Command<AdvanceCommand, 7>
{
    public :
        using Command<AdvanceCommand, 7>::Command;

        AdvanceCommand() = delete;
        AdvanceCommand(const AdvanceCommand &aOther) noexcept = default;
        AdvanceCommand(AdvanceCommand &&aOther) noexcept = default;

        virtual ~AdvanceCommand() = default;

        AdvanceCommand &operator=(const AdvanceCommand &aOther) noexcept = default;
        AdvanceCommand &operator=(AdvanceCommand &&aOther) noexcept = default;

        static const tbaricault::cli::Command &GetCli();

        // virtual std::unique_ptr<Response> Execute(Game &aGame, Trantorian &aTrantorian, std::queue<Event>& aEvents) override;
};
