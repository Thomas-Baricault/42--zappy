#pragma once

#include <string>
#include <tbaricault/cli.hpp>
#include <vector>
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
        static const Command &TeamStatus();
        static const Command &Drop();
        static const Command &Fork();
        static const Command &ForkEnd();
        static const Command &Incantation();
        static const Command &IncantationEnd();
        static const Command &Inventory();
        static const Command &Kick();
        static const Command &Left();
        static const Command &Right();
        static const Command &See();
        static const Command &SurvivalStatus();
        static const Command &Take();

        static const Command &Bct();
        static const Command &Ebo();
        static const Command &Edi();
        static const Command &Eht();
        static const Command &Enw();
        static const Command &Mct();
        static const Command &Mgn();
        static const Command &Mrz();
        static const Command &Msz();
        static const Command &Pbc();
        static const Command &Pdi();
        static const Command &Pdr();
        static const Command &Pex();
        static const Command &Pfk();
        static const Command &Pgt();
        static const Command &Pic();
        static const Command &Pie();
        static const Command &Pin();
        static const Command &Plv();
        static const Command &Pnw();
        static const Command &Ppo();
        static const Command &Sbp();
        static const Command &Seg();
        static const Command &Sgt();
        static const Command &Smg();
        static const Command &Sst();
        static const Command &Suc();
        static const Command &Tna();

        Command() = delete;
        Command(const Command &aOther) = default;
        Command(Command &&aOther) noexcept = default;
        Command(tbaricault::cli::Command aCommand, int aDelay = -1);

        ~Command() noexcept = default;

        Command &operator=(const Command &aOther) = default;
        Command &operator=(Command &&aOther) noexcept = default;

        virtual operator std::string() const override;

        bool IsReady() const noexcept;

        const tbaricault::cli::Command &GetCommand() const noexcept;

        template<typename T>
        const T &GetArg(const std::string &aName) const noexcept;
        template<typename T>
        const std::vector<T> &GetVarg(const std::string &aName) const noexcept;

        template<typename T>
        Command &SetArg(const std::string &aName, const T &aValue);
        template<typename T>
        Command &SetVarg(const std::string &aName, const std::vector<T> &aValue);

        int Consume(int aTime) noexcept;
};


#include "Command.tpp"
