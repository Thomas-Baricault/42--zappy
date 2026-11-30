#include "Options.hpp"

#include <charconv>
#include <string_view>
#include <system_error>


static int ParseInteger(const char *aValue, const char *aOption)
{
    int vParsed = 0;
    const std::string_view vInput(aValue);
    const auto vResult = std::from_chars(vInput.data(), vInput.data() + vInput.size(), vParsed);

    if (vResult.ec != std::errc{} || vResult.ptr != vInput.data() + vInput.size())
        throw std::invalid_argument(std::string("invalid value for ") + aOption);
    if (vParsed <= 0)
        throw std::invalid_argument(std::string(aOption) + " must be greater than zero");
    return vParsed;
}

static const char *ReadValue(int &aIndex, int aArgc, char **aArgv, const char *aOption)
{
    if (aIndex + 1 >= aArgc)
        throw std::invalid_argument(std::string("missing value for ") + aOption);
    return aArgv[++aIndex];
}


ServerOptions ParseOptions(int aArgc, char **aArgv)
{
    ServerOptions vOptions{};
    bool vHasPort = false;
    bool vHasWidth = false;
    bool vHasHeight = false;
    bool vHasClients = false;
    bool vHasTimeDivider = false;
    bool vHasTeams = false;

    for (int vIndex = 1; vIndex < aArgc; ++vIndex)
    {
        const std::string_view vOption(aArgv[vIndex]);

        if (vOption == "-n")
        {
            if (vHasTeams)
                throw std::invalid_argument("-n may only be specified once");
            vHasTeams = true;
            while (vIndex + 1 < aArgc && aArgv[vIndex + 1][0] != '-')
                vOptions.mTeams.emplace_back(aArgv[++vIndex]);
            if (vOptions.mTeams.empty())
                throw std::invalid_argument("-n requires at least one team name");
            continue;
        }

        const char *vValue = nullptr;
        if (vOption == "-p")
        {
            if (vHasPort)
                throw std::invalid_argument("-p may only be specified once");
            const int vPort = ParseInteger(ReadValue(vIndex, aArgc, aArgv, "-p"), "-p");
            if (vPort > 65535)
                throw std::invalid_argument("-p must be between 1 and 65535");
            vOptions.mPort = static_cast<std::uint16_t>(vPort);
            vHasPort = true;
        }
        else if (vOption == "-x")
        {
            if (vHasWidth)
                throw std::invalid_argument("-x may only be specified once");
            vValue = ReadValue(vIndex, aArgc, aArgv, "-x");
            vOptions.mWidth = ParseInteger(vValue, "-x");
            vHasWidth = true;
        }
        else if (vOption == "-y")
        {
            if (vHasHeight)
                throw std::invalid_argument("-y may only be specified once");
            vValue = ReadValue(vIndex, aArgc, aArgv, "-y");
            vOptions.mHeight = ParseInteger(vValue, "-y");
            vHasHeight = true;
        }
        else if (vOption == "-c")
        {
            if (vHasClients)
                throw std::invalid_argument("-c may only be specified once");
            vValue = ReadValue(vIndex, aArgc, aArgv, "-c");
            vOptions.mClientsPerTeam = ParseInteger(vValue, "-c");
            vHasClients = true;
        }
        else if (vOption == "-t")
        {
            if (vHasTimeDivider)
                throw std::invalid_argument("-t may only be specified once");
            vValue = ReadValue(vIndex, aArgc, aArgv, "-t");
            vOptions.mTimeDivider = ParseInteger(vValue, "-t");
            vHasTimeDivider = true;
        }
        else
        {
            throw std::invalid_argument(std::string("unknown option : ") + aArgv[vIndex]);
        }
    }

    if (!vHasPort || !vHasWidth || !vHasHeight || !vHasClients || !vHasTimeDivider || !vHasTeams)
        throw std::invalid_argument("all options -p, -x, -y, -n, -c and -t are required");

    for (std::size_t vIndex = 0; vIndex < vOptions.mTeams.size(); ++vIndex)
        for (std::size_t vOtherIndex = vIndex + 1; vOtherIndex < vOptions.mTeams.size();
             ++vOtherIndex)
            if (vOptions.mTeams[vIndex] == vOptions.mTeams[vOtherIndex])
                throw std::invalid_argument("team names must be unique");
    return vOptions;
}
