#pragma once

#include "Command.hpp"


template<typename This, int Delay>
std::unique_ptr<BaseCommand> Command<This, Delay>::NewInstance(tbaricault::cli::Command &aCommand)
{
    return std::make_unique<This>(Delay, aCommand);
}

template<typename This, int Delay>
const std::string &Command<This, Delay>::GetName() noexcept
{
    return This::GetCli().getName();
}
