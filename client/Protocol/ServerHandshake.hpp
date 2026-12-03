#pragma once

#include <string>

#include "../Network/TcpConnection.hpp"
#include "Protocol/LineReader.hpp"


struct ServerInfo
{
        int mAvailableConnections = 0;
        int mWidth = 0;
        int mHeight = 0;
};

class ServerHandshake
{
    public :
        static ServerInfo Perform(TcpConnection &aConnection, LineReader &aLineReader, const std::string &aTeamName);
};
