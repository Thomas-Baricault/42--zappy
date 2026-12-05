#pragma once

#include <tbaricault/cli.hpp>

#include "../../game/Trantorian.hpp"
#include "../events/Event.hpp"
#include "../responses/Response.hpp"
#include "Command.hpp"


class CommandBroadcast final
    : public Command<CommandBroadcast, 7>
{
    public :
        using Command<CommandBroadcast, 7>::Command;

        static const tbaricault::cli::Command &GetCli();

        CommandBroadcast() = delete;
        CommandBroadcast(const CommandBroadcast &aOther) noexcept = default;
        CommandBroadcast(CommandBroadcast &&aOther) noexcept = default;

        virtual ~CommandBroadcast() = default;

        CommandBroadcast &operator=(const CommandBroadcast &aOther) noexcept = default;
        CommandBroadcast &operator=(CommandBroadcast &&aOther) noexcept = default;

        virtual std::unique_ptr<Response> Execute(std::queue<std::unique_ptr<Event>> &aEvents, Trantorian &aTrantorian) override;
};
