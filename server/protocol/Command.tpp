#pragma once

#include "Command.hpp"


template<typename T>
Command &Command::SetArg(const std::string &aName, const T &aValue) noexcept
{
    this->mCommand.getArg<tbaricault::cli::Positional<T>>(aName).setValue(aValue);
    return *this;
}

template<typename T>
Command &Command::SetVarg(const std::string &aName, const std::vector<T> &aValue) noexcept
{
    this->mCommand.getArg<tbaricault::cli::Variadic<T>>(aName).setValue(aValue);
    return *this;
}
