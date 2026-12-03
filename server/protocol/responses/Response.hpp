#pragma once

#include <string>


class Response
{
    public :
        virtual operator std::string() const = 0;
};
