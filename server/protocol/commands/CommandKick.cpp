#include "CommandKick.hpp"


const tbaricault::cli::Command &CommandKick::GetCli()
{
    static tbaricault::cli::Command vCommand = tbaricault::cli::Command(false)
        .setName("avance");
    return vCommand;
}

std::unique_ptr<Response> CommandKick::Execute(std::queue<std::unique_ptr<Event>> &aEvents, Trantorian &aTrantorian)
{
    (void)aEvents;
    (void)aTrantorian;
    return nullptr;
}
