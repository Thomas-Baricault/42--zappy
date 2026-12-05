#pragma once

#include <tbaricault/cli.hpp>

#include "../../game/Trantorian.hpp"
#include "../events/Event.hpp"
#include "../responses/Response.hpp"
#include "Command.hpp"


class CommandKick final
    : public Command<CommandKick, 7>
{
    public :
        using Command<CommandKick, 7>::Command;

        static const tbaricault::cli::Command &GetCli();

        CommandKick() = delete;
        CommandKick(const CommandKick &aOther) noexcept = default;
        CommandKick(CommandKick &&aOther) noexcept = default;

        virtual ~CommandKick() = default;

        CommandKick &operator=(const CommandKick &aOther) noexcept = default;
        CommandKick &operator=(CommandKick &&aOther) noexcept = default;

        virtual std::unique_ptr<Response> Execute(std::queue<std::unique_ptr<Event>> &aEvents, Trantorian &aTrantorian) override;
};
