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
        static const std::unordered_map<std::string, const Command *> &All();

        static const Command &Advance();
        static const Command &Broadcast();
        static const Command &ConnectNbr();
        static const Command &Drop();
        static const Command &Fork();
        static const Command &Incantation();
        static const Command &Inventory();
        static const Command &Kick();
        static const Command &Left();
        static const Command &Right();
        static const Command &See();
        static const Command &Take();

        static const Command &Bct();
        static const Command &Mct();
        static const Command &Msz();
        static const Command &Tna();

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

        template<typename T, typename U>
        Command &SetArg(const std::string &aName, const U &aValue) noexcept;

        int Consume(int aTime) noexcept;
};


#include "Command.tpp"
