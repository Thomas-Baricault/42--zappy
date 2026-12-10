#pragma once

#include "Command.hpp"


template<typename T>
const T &Command::GetArg(const std::string &aName) const noexcept
{
    return this->mCommand.getArg<tbaricault::cli::Positional<T>>(aName).getValue();
}

template<typename T>
const std::vector<T> &Command::GetVarg(const std::string &aName) const noexcept
{
    return this->mCommand.getArg<tbaricault::cli::Variadic<T>>(aName).getValue();
}

template<typename T>
Command &Command::SetArg(const std::string &aName, const T &aValue)
{
    this->mCommand.getArg<tbaricault::cli::Positional<T>>(aName).setValue(aValue);
    return *this;
}

template<typename T>
Command &Command::SetVarg(const std::string &aName, const std::vector<T> &aValue)
{
    this->mCommand.getArg<tbaricault::cli::Variadic<T>>(aName).setValue(aValue);
    return *this;
}
