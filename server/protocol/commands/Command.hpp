#pragma once

#include <string>

#include "BaseCommand.hpp"


template<typename This, int Delay>
class Command
    : public BaseCommand
{
    public:
        using BaseCommand::BaseCommand;

        static std::unique_ptr<BaseCommand> NewInstance(tbaricault::cli::Command &aCommand);
        static const std::string &GetName() noexcept;
};


#include "Command.tpp"
