#pragma once

#include <tbaricault/cli.hpp>

#include "../../game/Trantorian.hpp"
#include "../events/Event.hpp"
#include "../responses/Response.hpp"
#include "Command.hpp"


class CommandFork final
    : public Command<CommandFork, 42>
{
    public :
        using Command<CommandFork, 42>::Command;

        static const tbaricault::cli::Command &GetCli();

        CommandFork() = delete;
        CommandFork(const CommandFork &aOther) noexcept = default;
        CommandFork(CommandFork &&aOther) noexcept = default;

        virtual ~CommandFork() = default;

        CommandFork &operator=(const CommandFork &aOther) noexcept = default;
        CommandFork &operator=(CommandFork &&aOther) noexcept = default;

        virtual std::unique_ptr<Response> Execute(std::queue<std::unique_ptr<Event>> &aEvents, Trantorian &aTrantorian) override;
};
