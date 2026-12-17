#include "PlayerState.hpp"

#include <charconv>
#include <sstream>
#include <stdexcept>
#include <string>


static constexpr std::array<const char *, static_cast<std::size_t>(Resource::Count)> ResourceNames{
    "nourriture",
    "linemate",
    "deraumere",
    "sibur",
    "mendiane",
    "phiras",
    "thystame",
};

static std::string ParseContents(const std::string &aLine)
{
    if (aLine.size() < 2 || aLine.front() != '{' || aLine.back() != '}')
        throw std::runtime_error("Invalid braced server response");

    return aLine.substr(1, aLine.size() - 2);
}

static std::size_t ParseResource(const std::string &aName)
{
    for (std::size_t vIndex = 0; vIndex < ResourceNames.size(); ++vIndex)
        if (aName == ResourceNames[vIndex])
            return vIndex;

    throw std::runtime_error("Unknown resource '" + aName + "' in server response");
}

const char *PlayerState::GetResourceName(Resource aResource)
{
    const std::size_t vIndex = static_cast<std::size_t>(aResource);
    if (vIndex >= ResourceNames.size())
        throw std::out_of_range("Invalid resource value");

    return ResourceNames[vIndex];
}

int PlayerState::ParseAvailableConnections(const std::string &aLine)
{
    int vAvailableConnections = 0;
    const char *vEnd = aLine.data() + aLine.size();
    const auto [vParsedEnd, vError] = std::from_chars(aLine.data(), vEnd, vAvailableConnections);

    if (vError != std::errc() || vParsedEnd != vEnd || vAvailableConnections < 0)
        throw std::runtime_error("Invalid available-connection count in server response");

    return vAvailableConnections;
}

int PlayerState::ParseLifeUnits(const std::string &aLine)
{
    int vLifeUnits = 0;
    const char *vEnd = aLine.data() + aLine.size();
    const auto [vParsedEnd, vError] = std::from_chars(aLine.data(), vEnd, vLifeUnits);

    if (vError != std::errc() || vParsedEnd != vEnd || vLifeUnits < 0)
        throw std::runtime_error("Invalid life-unit count in server response");

    return vLifeUnits;
}

TeamPopulation PlayerState::ParseTeamPopulation(const std::string &aLine)
{
    TeamPopulation vPopulation;
    std::istringstream vStream(aLine);
    std::string vExtra;
    if (!(vStream >> vPopulation.mPlayers >> vPopulation.mEggs >>
        vPopulation.mForksPending >> vPopulation.mFreeConnections) ||
        (vStream >> vExtra) ||
        vPopulation.mPlayers < 0 ||
        vPopulation.mEggs < 0 ||
        vPopulation.mForksPending < 0 ||
        vPopulation.mFreeConnections < 0)
        throw std::runtime_error("Invalid team-population status from server");

    return vPopulation;
}

std::array<int, static_cast<std::size_t>(Resource::Count)> PlayerState::ParseInventory(const std::string &aLine)
{
    std::array<int, static_cast<std::size_t>(Resource::Count)> vInventory{};
    std::array<bool, static_cast<std::size_t>(Resource::Count)> vSeen{};
    const std::string vContents = ParseContents(aLine);

    if (vContents.find_first_not_of(" \t\r\n") == std::string::npos)
        return vInventory;

    std::istringstream vStream(vContents);
    std::string vEntry;
    while (std::getline(vStream, vEntry, ','))
    {
        std::istringstream vEntryStream(vEntry);
        std::string vName;
        std::string vExtra;
        int vCount = 0;

        if (!(vEntryStream >> vName >> vCount) || vCount < 0 || (vEntryStream >> vExtra))
            throw std::runtime_error("Invalid inventory entry in server response");

        const std::size_t vResource = ParseResource(vName);
        if (vSeen[vResource])
            throw std::runtime_error("Duplicate resource in inventory response");

        vSeen[vResource] = true;
        vInventory[vResource] = vCount;
    }

    return vInventory;
}

std::vector<TileContents> PlayerState::ParseVision(const std::string &aLine)
{
    const std::string vContents = ParseContents(aLine);
    if (vContents.empty())
        throw std::runtime_error("Vision response contains no tiles");

    std::vector<TileContents> vTiles;
    std::istringstream vStream(vContents);
    std::string vCell;
    while (std::getline(vStream, vCell, ','))
    {
        TileContents vTile;
        std::istringstream vCellStream(vCell);
        std::string vItem;
        while (vCellStream >> vItem)
            if (vItem == "player")
                ++vTile.mPlayers;
            else
                ++vTile.mResources[ParseResource(vItem)];
        vTiles.push_back(vTile);
    }

    return vTiles;
}
