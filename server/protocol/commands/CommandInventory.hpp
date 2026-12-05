#pragma once

#include <tbaricault/cli.hpp>

#include "../../game/Trantorian.hpp"
#include "../events/Event.hpp"
#include "../responses/Response.hpp"
#include "Command.hpp"


class CommandInventory final
    : public Command<CommandInventory, 1>
{
    public :
        using Command<CommandInventory, 1>::Command;

        static const tbaricault::cli::Command &GetCli();

        CommandInventory() = delete;
        CommandInventory(const CommandInventory &aOther) noexcept = default;
        CommandInventory(CommandInventory &&aOther) noexcept = default;

        virtual ~CommandInventory() = default;

        CommandInventory &operator=(const CommandInventory &aOther) noexcept = default;
        CommandInventory &operator=(CommandInventory &&aOther) noexcept = default;

        virtual std::unique_ptr<Response> Execute(std::queue<std::unique_ptr<Event>> &aEvents, Trantorian &aTrantorian) override;
};
