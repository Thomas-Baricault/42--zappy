#include "ServerHandshake.hpp"

#include <charconv>
#include <chrono>
#include <sstream>
#include <stdexcept>
#include <string>


static constexpr std::chrono::milliseconds HandshakeTimeout(4200);


static int ParseAvailableConnections(const std::string &aLine)
{
    int vAvailableConnections = 0;
    const char *vEnd = aLine.data() + aLine.size();
    const auto [vParsedEnd, vError] = std::from_chars(aLine.data(), vEnd, vAvailableConnections);

    if (vError != std::errc() || vParsedEnd != vEnd || vAvailableConnections < 0)
        throw std::runtime_error("Invalid available-connection count in server handshake.");

    return vAvailableConnections;
}

static void ParseDimensions(const std::string &aLine, ServerInfo &aServerInfo)
{
    std::istringstream vStream(aLine);
    std::string vExtra;

    if (!(vStream >> aServerInfo.mWidth >> aServerInfo.mHeight) || (vStream >> vExtra) || aServerInfo.mWidth <= 0 || aServerInfo.mHeight <= 0)
        throw std::runtime_error("Invalid world dimensions in server handshake.");
}

ServerInfo ServerHandshake::Perform(TcpConnection &aConnection, LineReader &aLineReader, const std::string &aTeamName)
{
    if (aLineReader.ReadLine(HandshakeTimeout) != "BIENVENUE")
    {
        aConnection.Close();
        throw std::runtime_error("Unexpected greeting received from server.");
    }

    aConnection.Send(aTeamName + "\n");

    ServerInfo vServerInfo;
    vServerInfo.mAvailableConnections = ParseAvailableConnections(aLineReader.ReadLine(HandshakeTimeout));
    ParseDimensions(aLineReader.ReadLine(HandshakeTimeout), vServerInfo);
    return vServerInfo;
}
