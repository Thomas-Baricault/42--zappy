#pragma once

#include <string>

#include "Response.hpp"


class ResponseString final
    : public Response
{
    private:
        std::string mData;

    public :
        ResponseString() = delete;
        ResponseString(const ResponseString &aOther) = default;
        ResponseString(ResponseString &&aOther) noexcept = default;
        ResponseString(std::string aData) noexcept;

        virtual ~ResponseString() = default;

        ResponseString &operator=(const ResponseString &aOther) = default;
        ResponseString &operator=(ResponseString &&aOther) noexcept = default;

        virtual operator std::string() const override;
};
