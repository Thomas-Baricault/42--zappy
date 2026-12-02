#include <iostream>
#include <span>
#include <string>
#include <tbaricault/cli.hpp>
#include <tbaricault/sockets.hpp>

#include "network/Server.hpp"


int callback(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand)
{
    auto &vOut = aContext.getOut();
    int vPort = aCommand.getArg<tbaricault::cli::Optional<int>>("port");
    if (tbaricault::sockets::Runtime _{})
    {
        Server vServer(aCommand.getArg<tbaricault::cli::Optional<int>>("time"));
        if (!vServer.bind({"0.0.0.0", static_cast<uint16_t>(vPort)}))
            throw std::runtime_error("failed to bind");
        vOut << "Server binded at 0.0.0.0:" << vPort << std::endl;
        vServer.run();
    }
    return 0;
}

int main(int argc, char **argv)
{
    tbaricault::cli::run(
        tbaricault::cli::Command()
            .setName(argv[0])
            .setDescription("Zappy Server")
            .setCallback(callback)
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
                     .setDescription("Time unit divider (the greater t is, the faster the game will go)")),
        std::span(argv + 1, argc - 1));
    return 0;
}
