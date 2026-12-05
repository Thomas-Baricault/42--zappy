#pragma once

#include <tbaricault/cli.hpp>

#include "../../game/Trantorian.hpp"
#include "../events/Event.hpp"
#include "../responses/Response.hpp"
#include "Command.hpp"


class CommandIncantation final
    : public Command<CommandIncantation, 300>
{
    public :
        using Command<CommandIncantation, 300>::Command;

        static const tbaricault::cli::Command &GetCli();

        CommandIncantation() = delete;
        CommandIncantation(const CommandIncantation &aOther) noexcept = default;
        CommandIncantation(CommandIncantation &&aOther) noexcept = default;

        virtual ~CommandIncantation() = default;

        CommandIncantation &operator=(const CommandIncantation &aOther) noexcept = default;
        CommandIncantation &operator=(CommandIncantation &&aOther) noexcept = default;

        virtual std::unique_ptr<Response> Execute(std::queue<std::unique_ptr<Event>> &aEvents, Trantorian &aTrantorian) override;
};
