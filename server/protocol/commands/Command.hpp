#pragma once

#include <string>

#include "BaseCommand.hpp"


template<typename This, int Delay = 0>
class Command
    : public BaseCommand
{
    public:
        using BaseCommand::BaseCommand;

        Command() = delete;
        Command(const Command &aOther) noexcept = default;
        Command(Command &&aOther) noexcept = default;

        virtual ~Command() = default;

        Command &operator=(const Command &aOther) noexcept = default;
        Command &operator=(Command &&aOther) noexcept = default;

        static std::unique_ptr<BaseCommand> NewInstance(tbaricault::cli::Command &aCommand);
        static const std::string &GetName() noexcept;
};


#include "Command.tpp"
