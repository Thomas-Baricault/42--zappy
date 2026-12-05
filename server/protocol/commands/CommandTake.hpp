#pragma once

#include <tbaricault/cli.hpp>

#include "../../game/Trantorian.hpp"
#include "../events/Event.hpp"
#include "../responses/Response.hpp"
#include "Command.hpp"


class CommandTake final
    : public Command<CommandTake, 7>
{
    public :
        using Command<CommandTake, 7>::Command;

        static const tbaricault::cli::Command &GetCli();

        CommandTake() = delete;
        CommandTake(const CommandTake &aOther) noexcept = default;
        CommandTake(CommandTake &&aOther) noexcept = default;

        virtual ~CommandTake() = default;

        CommandTake &operator=(const CommandTake &aOther) noexcept = default;
        CommandTake &operator=(CommandTake &&aOther) noexcept = default;

        virtual std::unique_ptr<Response> Execute(std::queue<std::unique_ptr<Event>> &aEvents, Trantorian &aTrantorian) override;
};
