#include <iostream>
#include <span>
#include <stdexcept>
#include <string>
#include <tbaricault/cli.hpp>
#include <tbaricault/sockets.hpp>

#include "game/Map.hpp"
#include "game/Team.hpp"
#include "network/Server.hpp"


// TODO handle Ctrl+C
int Callback(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand)
{
    auto &vOut = aContext.getOut();
    auto vPort = aCommand.getArg<tbaricault::cli::Optional<int>>("port").getValue();
    auto vWidth = aCommand.getArg<tbaricault::cli::Optional<int>>("width").getValue();
    auto vHeight = aCommand.getArg<tbaricault::cli::Optional<int>>("height").getValue();
    auto vTeams = aCommand.getArg<tbaricault::cli::Multiple<std::string>>("teams").getValue();
    auto vClients = aCommand.getArg<tbaricault::cli::Optional<int>>("clients").getValue();
    auto vTime = aCommand.getArg<tbaricault::cli::Optional<int>>("time").getValue();
    auto vDensity = aCommand.getArg<tbaricault::cli::Optional<float>>("density").getValue();
    if (vTeams.empty())
        throw std::runtime_error("there must be at least one team");
    for (const auto &vTeam : vTeams)
        Team::New(vTeam, vClients);
    Map::Instance().Resize({vWidth, vHeight});
    Map::Instance().Generate(vDensity);
    if (tbaricault::sockets::Runtime _{})
    {
        Server &vServer = Server::New(vTime);
        if (!vServer.bind({"0.0.0.0", static_cast<uint16_t>(vPort)}))
            throw std::runtime_error("failed to bind");
        vOut << "Server binded at 0.0.0.0:" << vPort << std::endl;
        vServer.Run();
    }
    return 0;
}

int main(int argc, char **argv)
{
    try
    {
        return tbaricault::cli::run(
            tbaricault::cli::Command()
                .setName(argv[0])
                .setDescription("Zappy Server")
                .setCallback(Callback)
                .add(tbaricault::cli::Optional<int>()
                        .setName("port")
                        .setShort('p')
                        .setValueName("port")
                        .setDescription("Port number")
                        .setDefault(7373))
                .add(tbaricault::cli::Optional<int>()
                        .setName("width")
                        .setShort('x')
                        .setValueName("width")
                        .setDescription("World width")
                        .setDefault(10))
                .add(tbaricault::cli::Optional<int>()
                        .setName("height")
                        .setShort('y')
                        .setValueName("height")
                        .setDescription("World height")
                        .setDefault(10))
                .add(tbaricault::cli::Multiple<std::string>()
                        .setName("teams")
                        .setShort('n')
                        .setValueName("team")
                        .setDescription("Team names"))
                .add(tbaricault::cli::Optional<int>()
                        .setName("clients")
                        .setShort('c')
                        .setValueName("nb")
                        .setDescription("Number of clients authorized at the beginning of the game for each team")
                        .setDefault(3))
                .add(tbaricault::cli::Optional<int>()
                        .setName("time")
                        .setShort('t')
                        .setValueName("t")
                        .setDescription("Time unit divider (the greater t is, the faster the game will go)")
                        .setDefault(1))
                .add(tbaricault::cli::Optional<float>()
                        .setName("density")
                        .setShort('d')
                        .setDescription("Resources density (number per map cell for each resource)")
                        .setDefault(0.3)),
            std::span(argv + 1, argc - 1));
    }
    catch (const std::bad_alloc &)
    {
        std::cerr << "Error: program ran out of memory" << std::endl;
        return 1;
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}
