#pragma once

#include <string>


class Response
{
    public :
        Response() noexcept = default;
        Response(const Response &aOther) noexcept = default;
        Response(Response &&aOther) noexcept = default;

        virtual ~Response() noexcept = default;

        Response &operator=(const Response &aOther) noexcept = default;
        Response &operator=(Response &&aOther) noexcept = default;

        virtual operator std::string() const = 0;
};
