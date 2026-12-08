#include <exception>
#include <iostream>
#include <stdexcept>

#include "../common/Colors.hpp"
#include "Parameters/ArgumentsParser.hpp"
#include "Network/TcpConnection.hpp"
#include "Protocol/LineReader.hpp"
#include "Protocol/ServerHandshake.hpp"


int main(int aArgc, char **aArgv)
{
    try
    {
        const Parameters vParameters = ArgumentsParser::ParseArguments(aArgc, aArgv);
        tbaricault::sockets::Runtime vSocketsRuntime;
        if (!vSocketsRuntime)
            throw std::runtime_error("Failed to initialize the sockets runtime.");

        TcpConnection vTcpConnection(vParameters.mHostname, vParameters.mPort);
        LineReader vLineReader(vTcpConnection);
        const ServerInfo vServerInfo = ServerHandshake::Perform(vTcpConnection, vLineReader, vParameters.mTeamName);

        std::cout << "Connected to " << vParameters.mHostname << ":" << vParameters.mPort << '\n'
                  << "Available connections : " << vServerInfo.mAvailableConnections << '\n'
                  << "World size : " << vServerInfo.mWidth << "x" << vServerInfo.mHeight << std::endl;
    }
    catch (const std::exception &aError)
    {
        std::cerr << Deny << Red << " " << aError.what() << Reset_Color << std::endl;
        return 1;
    }

    return 0;
}
