#pragma once

#include <tbaricault/cli.hpp>

#include "../../game/Trantorian.hpp"
#include "../events/Event.hpp"
#include "../responses/Response.hpp"
#include "Command.hpp"


class CommandAdvance final
    : public Command<CommandAdvance, 7>
{
    public :
        using Command<CommandAdvance, 7>::Command;

        static const tbaricault::cli::Command &GetCli();

        CommandAdvance() = delete;
        CommandAdvance(const CommandAdvance &aOther) noexcept = default;
        CommandAdvance(CommandAdvance &&aOther) noexcept = default;

        virtual ~CommandAdvance() = default;

        CommandAdvance &operator=(const CommandAdvance &aOther) noexcept = default;
        CommandAdvance &operator=(CommandAdvance &&aOther) noexcept = default;

        virtual std::unique_ptr<Response> Execute(std::queue<std::unique_ptr<Event>> &aEvents, Trantorian &aTrantorian) override;
};
