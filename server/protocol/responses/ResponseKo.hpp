#pragma once

#include <string>

#include "Response.hpp"


class ResponseKo final
    : public Response
{
    public :
        ResponseKo() noexcept = default;
        ResponseKo(const ResponseKo &aOther) noexcept = default;
        ResponseKo(ResponseKo &&aOther) noexcept = default;

        virtual ~ResponseKo() = default;

        ResponseKo &operator=(const ResponseKo &aOther) noexcept = default;
        ResponseKo &operator=(ResponseKo &&aOther) noexcept = default;

        virtual operator std::string() const override;
};
