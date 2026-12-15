#pragma once

#include <array>
#include <cstddef>
#include <string>
#include <vector>


enum class Resource : std::size_t
{
    Food,
    Linemate,
    Deraumere,
    Sibur,
    Mendiane,
    Phiras,
    Thystame,
    Count,
};

struct TileContents
{
    std::array<int, static_cast<std::size_t>(Resource::Count)> mResources{};
    int mPlayers = 0;
};

struct PlayerState
{
    int mAvailableConnections = 0;
    std::array<int, static_cast<std::size_t>(Resource::Count)> mInventory{};
    std::vector<TileContents> mVision;

    static const char *GetResourceName(Resource aResource);
    static int ParseAvailableConnections(const std::string &aLine);
    static std::array<int, static_cast<std::size_t>(Resource::Count)> ParseInventory(const std::string &aLine);
    static std::vector<TileContents> ParseVision(const std::string &aLine);
};
