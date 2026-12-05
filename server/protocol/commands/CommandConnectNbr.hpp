#pragma once

#include <tbaricault/cli.hpp>

#include "../../game/Trantorian.hpp"
#include "../events/Event.hpp"
#include "../responses/Response.hpp"
#include "Command.hpp"


class CommandConnectNbr final
    : public Command<CommandConnectNbr, 0>
{
    public :
        using Command<CommandConnectNbr, 0>::Command;

        static const tbaricault::cli::Command &GetCli();

        CommandConnectNbr() = delete;
        CommandConnectNbr(const CommandConnectNbr &aOther) noexcept = default;
        CommandConnectNbr(CommandConnectNbr &&aOther) noexcept = default;

        virtual ~CommandConnectNbr() = default;

        CommandConnectNbr &operator=(const CommandConnectNbr &aOther) noexcept = default;
        CommandConnectNbr &operator=(CommandConnectNbr &&aOther) noexcept = default;

        virtual std::unique_ptr<Response> Execute(std::queue<std::unique_ptr<Event>> &aEvents, Trantorian &aTrantorian) override;
};
