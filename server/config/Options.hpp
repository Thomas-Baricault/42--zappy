#pragma once

#include <cstdint>
#include <string>
#include <vector>


struct ServerOptions final
{
        std::uint16_t mPort;
        int mWidth;
        int mHeight;
        int mClientsPerTeam;
        int mTimeDivider;
        std::vector<std::string> mTeams;
};


ServerOptions ParseOptions(int aArgc, char **aArgv);
