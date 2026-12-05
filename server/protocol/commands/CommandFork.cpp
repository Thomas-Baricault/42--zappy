#include "CommandFork.hpp"


const tbaricault::cli::Command &CommandFork::GetCli()
{
    static tbaricault::cli::Command vCommand = tbaricault::cli::Command(false)
        .setName("avance");
    return vCommand;
}

std::unique_ptr<Response> CommandFork::Execute(std::queue<std::unique_ptr<Event>> &aEvents, Trantorian &aTrantorian)
{
    (void)aEvents;
    (void)aTrantorian;
    return nullptr;
}
