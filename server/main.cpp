#include <iostream>
#include <span>
#include <stdexcept>
#include <string>
#include <tbaricault/cli.hpp>
#include <tbaricault/math.hpp>
#include <tbaricault/sockets.hpp>

#include "network/Server.hpp"


int Callback(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand)
{
    auto &vOut = aContext.getOut();
    int vPort = aCommand.getArg<tbaricault::cli::Optional<int>>("port");
    if (tbaricault::sockets::Runtime _{})
    {
        Server vServer(
            aCommand.getArg<tbaricault::cli::Optional<int>>("time"),
            aCommand.getArg<tbaricault::cli::Multiple<std::string>>("teams"),
            tbaricault::math::Vector2<int>(
                aCommand.getArg<tbaricault::cli::Optional<int>>("width"),
                aCommand.getArg<tbaricault::cli::Optional<int>>("height")
            )
        );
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
                        .setDescription("Number of clients authorized at the beginning of the game")
                        .setDefault(20))
                .add(tbaricault::cli::Optional<int>()
                        .setName("time")
                        .setShort('t')
                        .setValueName("t")
                        .setDescription("Time unit divider (the greater t is, the faster the game will go)")
                        .setDefault(1)),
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
