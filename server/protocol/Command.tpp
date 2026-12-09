#pragma once

#include "Command.hpp"


template<typename T, typename U>
Command &Command::SetArg(const std::string &aName, const U &aValue) noexcept
{
    this->mCommand.getArg<T>(aName).setValue(aValue);
    return *this;
}
