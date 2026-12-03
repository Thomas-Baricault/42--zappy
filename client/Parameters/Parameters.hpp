#pragma once

#include <cstdint>
#include <string>


struct Parameters
{
        std::string mTeamName;
        std::uint16_t mPort = 0;
        std::string mHostname = "localhost";
};
