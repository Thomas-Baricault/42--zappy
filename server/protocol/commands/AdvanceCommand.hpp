#pragma once

#include <tbaricault/cli.hpp>

#include "../../game/Game.hpp"
#include "../../game/Trantorian.hpp"
#include "../events/Event.hpp"
#include "../responses/Response.hpp"
#include "Command.hpp"


class AdvanceCommand
    : public Command<AdvanceCommand, 7>
{
    public :
        using Command<AdvanceCommand, 7>::Command;

        static const tbaricault::cli::Command &GetCli();

        AdvanceCommand() = delete;
        AdvanceCommand(const AdvanceCommand &aOther) noexcept = default;
        AdvanceCommand(AdvanceCommand &&aOther) noexcept = default;

        virtual ~AdvanceCommand() = default;

        AdvanceCommand &operator=(const AdvanceCommand &aOther) noexcept = default;
        AdvanceCommand &operator=(AdvanceCommand &&aOther) noexcept = default;

        virtual std::unique_ptr<Response> Execute(std::queue<std::unique_ptr<Event>> &aEvents, Game &aGame, Trantorian &aTrantorian) override;
};
