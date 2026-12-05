#include "ResponseString.hpp"


ResponseString::ResponseString(std::string aData) noexcept
    : mData(std::move(aData))
{
    return;
}


ResponseString::operator std::string() const
{
    return this->mData;
}
