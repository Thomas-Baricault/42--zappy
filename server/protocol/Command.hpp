#pragma once

#include <string>
#include <tbaricault/cli.hpp>
#include <unordered_map>

#include "Message.hpp"


class Command final
    : public Message
{
    private :
        tbaricault::cli::Command mCommand;
        int mDelay;

    public :
        static const std::unordered_map<std::string, Command> &All();

        static Command Advance();
        static Command Broadcast();
        static Command ConnectNbr();
        static Command Drop();
        static Command Fork();
        static Command Incantation();
        static Command Inventory();
        static Command Kick();
        static Command Left();
        static Command Right();
        static Command See();
        static Command Take();

        Command() = delete;
        Command(const Command &aOther) = default;
        Command(Command &&aOther) noexcept = default;
        Command(tbaricault::cli::Command aCommand, int aDelay = -1) noexcept;

        ~Command() noexcept = default;

        Command &operator=(const Command &aOther) = default;
        Command &operator=(Command &&aOther) noexcept = default;

        virtual operator std::string() const override;

        bool IsReady() const noexcept;

        const tbaricault::cli::Command &GetCommand() const noexcept;

        int Consume(int aTime) noexcept;
};
