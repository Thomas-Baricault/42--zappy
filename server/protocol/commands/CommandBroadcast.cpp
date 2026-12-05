#include "CommandBroadcast.hpp"


const tbaricault::cli::Command &CommandBroadcast::GetCli()
{
    static tbaricault::cli::Command vCommand = tbaricault::cli::Command(false)
        .setName("avance");
    return vCommand;
}

std::unique_ptr<Response> CommandBroadcast::Execute(std::queue<std::unique_ptr<Event>> &aEvents, Trantorian &aTrantorian)
{
    (void)aEvents;
    (void)aTrantorian;
    return nullptr;
}
