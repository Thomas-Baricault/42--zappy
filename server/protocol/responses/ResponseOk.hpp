#pragma once

#include <string>

#include "Response.hpp"


class ResponseOk final
    : public Response
{
    public :
        ResponseOk() noexcept = default;
        ResponseOk(const ResponseOk &aOther) noexcept = default;
        ResponseOk(ResponseOk &&aOther) noexcept = default;

        virtual ~ResponseOk() noexcept = default;

        ResponseOk &operator=(const ResponseOk &aOther) noexcept = default;
        ResponseOk &operator=(ResponseOk &&aOther) noexcept = default;

        virtual operator std::string() const override;
};
