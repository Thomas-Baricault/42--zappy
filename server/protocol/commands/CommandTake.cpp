#include "CommandTake.hpp"


const tbaricault::cli::Command &CommandTake::GetCli()
{
    static tbaricault::cli::Command vCommand = tbaricault::cli::Command(false)
        .setName("prend")
        .add(tbaricault::cli::Positional<std::string>()
            .setName("object"));
    return vCommand;
}

std::unique_ptr<Response> CommandTake::Execute(std::queue<std::unique_ptr<Event>> &aEvents, Trantorian &aTrantorian)
{
    (void)aEvents;
    (void)aTrantorian;
    return nullptr;
}
