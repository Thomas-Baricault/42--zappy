#include "ArgumentsParser.hpp"

#include <charconv>
#include <limits>
#include <stdexcept>
#include <string>

#include <../../common/Colors.hpp>


static std::string GetUsage(const std::string &aProgramName)
{
    return std::string(Purple) + "Usage : " + Yellow + aProgramName + " -n <team> -p <port> [-h <hostname>]" + Reset_Color;
}

static std::uint16_t ParsePort(const std::string &aValue, const std::string &aUsage)
{
    unsigned int vPort = 0;
    const char *vEnd = aValue.data() + aValue.size();
    const auto [vParsedEnd, vError] = std::from_chars(aValue.data(), vEnd, vPort);

    if (vError != std::errc() || vParsedEnd != vEnd || vPort == 0 || vPort > std::numeric_limits<std::uint16_t>::max())
        throw std::invalid_argument("Invalid port '" + aValue + "'\n" + aUsage);

    return static_cast<std::uint16_t>(vPort);
}

Parameters ArgumentsParser::ParseArguments(int aArgc, char **aArgv)
{
    if (aArgc < 1 || aArgv == nullptr)
        throw std::invalid_argument("Invalid argument list");

    const std::string vProgramName = aArgv[0] != nullptr && aArgv[0][0] != '\0' ? aArgv[0] : "client";
    const std::string vUsage = GetUsage(vProgramName);

    Parameters vParameters;
    bool vHasTeam = false;
    bool vHasPort = false;
    bool vHasHostname = false;

    for (int vIndex = 1; vIndex < aArgc; ++vIndex)
    {
        if (aArgv[vIndex] == nullptr)
            throw std::invalid_argument("Invalid argument list\n" + vUsage);

        const std::string vOption = aArgv[vIndex];
        if (vOption != "-n" && vOption != "-p" && vOption != "-h")
            throw std::invalid_argument("Unknown option '" + vOption + "'\n" + vUsage);

        if (vIndex + 1 >= aArgc || aArgv[vIndex + 1] == nullptr || aArgv[vIndex + 1][0] == '\0' || aArgv[vIndex + 1][0] == '-')
            throw std::invalid_argument("Missing value for option '" + vOption + "'\n" + vUsage);

        const std::string vValue = aArgv[++vIndex];
        if (vOption == "-n")
        {
            if (vHasTeam)
                throw std::invalid_argument("Option '-n' can only be specified once\n" + vUsage);
            vParameters.mTeamName = vValue;
            vHasTeam = true;
        }
        else if (vOption == "-p")
        {
            if (vHasPort)
                throw std::invalid_argument("Option '-p' can only be specified once\n" + vUsage);
            vParameters.mPort = ParsePort(vValue, vUsage);
            vHasPort = true;
        }
        else
        {
            if (vHasHostname)
                throw std::invalid_argument("Option '-h' can only be specified once\n" + vUsage);
            vParameters.mHostname = vValue;
            vHasHostname = true;
        }
    }

    if (!vHasTeam || !vHasPort)
    {
        std::string vMissingOptions;
        if (!vHasTeam)
            vMissingOptions += " -n";
        if (!vHasPort)
            vMissingOptions += " -p";
        throw std::invalid_argument("Missing required option(s):" + vMissingOptions + "\n" + vUsage);
    }

    return vParameters;
}
