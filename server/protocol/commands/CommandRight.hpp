#pragma once

#include <tbaricault/cli.hpp>

#include "../../game/Trantorian.hpp"
#include "../events/Event.hpp"
#include "../responses/Response.hpp"
#include "Command.hpp"


class CommandRight final
    : public Command<CommandRight, 7>
{
    public :
        using Command<CommandRight, 7>::Command;

        static const tbaricault::cli::Command &GetCli();

        CommandRight() = delete;
        CommandRight(const CommandRight &aOther) noexcept = default;
        CommandRight(CommandRight &&aOther) noexcept = default;

        virtual ~CommandRight() = default;

        CommandRight &operator=(const CommandRight &aOther) noexcept = default;
        CommandRight &operator=(CommandRight &&aOther) noexcept = default;

        virtual std::unique_ptr<Response> Execute(std::queue<std::unique_ptr<Event>> &aEvents, Trantorian &aTrantorian) override;
};
