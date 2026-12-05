#pragma once

#include <tbaricault/cli.hpp>

#include "../../game/Trantorian.hpp"
#include "../events/Event.hpp"
#include "../responses/Response.hpp"
#include "Command.hpp"


class CommandSee final
    : public Command<CommandSee, 7>
{
    public :
        using Command<CommandSee, 7>::Command;

        static const tbaricault::cli::Command &GetCli();

        CommandSee() = delete;
        CommandSee(const CommandSee &aOther) noexcept = default;
        CommandSee(CommandSee &&aOther) noexcept = default;

        virtual ~CommandSee() = default;

        CommandSee &operator=(const CommandSee &aOther) noexcept = default;
        CommandSee &operator=(CommandSee &&aOther) noexcept = default;

        virtual std::unique_ptr<Response> Execute(std::queue<std::unique_ptr<Event>> &aEvents, Trantorian &aTrantorian) override;
};
