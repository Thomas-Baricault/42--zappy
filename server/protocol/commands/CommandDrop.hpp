#pragma once

#include <tbaricault/cli.hpp>

#include "../../game/Trantorian.hpp"
#include "../events/Event.hpp"
#include "../responses/Response.hpp"
#include "Command.hpp"


class CommandDrop final
    : public Command<CommandDrop, 7>
{
    public :
        using Command<CommandDrop, 7>::Command;

        static const tbaricault::cli::Command &GetCli();

        CommandDrop() = delete;
        CommandDrop(const CommandDrop &aOther) noexcept = default;
        CommandDrop(CommandDrop &&aOther) noexcept = default;

        virtual ~CommandDrop() = default;

        CommandDrop &operator=(const CommandDrop &aOther) noexcept = default;
        CommandDrop &operator=(CommandDrop &&aOther) noexcept = default;

        virtual std::unique_ptr<Response> Execute(std::queue<std::unique_ptr<Event>> &aEvents, Trantorian &aTrantorian) override;
};
