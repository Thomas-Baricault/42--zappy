#pragma once

#include <tbaricault/cli.hpp>

#include "../../game/Trantorian.hpp"
#include "../events/Event.hpp"
#include "../responses/Response.hpp"
#include "Command.hpp"


class CommandLeft final
    : public Command<CommandLeft, 7>
{
    public :
        using Command<CommandLeft, 7>::Command;

        static const tbaricault::cli::Command &GetCli();

        CommandLeft() = delete;
        CommandLeft(const CommandLeft &aOther) noexcept = default;
        CommandLeft(CommandLeft &&aOther) noexcept = default;

        virtual ~CommandLeft() = default;

        CommandLeft &operator=(const CommandLeft &aOther) noexcept = default;
        CommandLeft &operator=(CommandLeft &&aOther) noexcept = default;

        virtual std::unique_ptr<Response> Execute(std::queue<std::unique_ptr<Event>> &aEvents, Trantorian &aTrantorian) override;
};
