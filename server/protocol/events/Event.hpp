#pragma once

#include <string>


class Event
{
    public :
        virtual operator std::string() const = 0;
};
