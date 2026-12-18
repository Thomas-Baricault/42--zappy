#pragma once

#include <string>


struct ProtocolMessage
{
    enum class Type
    {
        Response,
        Broadcast,
        Movement,
        Elevation,
        Death,
    };

    Type mType = Type::Response;
    std::string mLine;
    std::string mCommand;
};
