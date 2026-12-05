#include "../responses/ResponseOk.hpp"
#include "CommandLeft.hpp"


const tbaricault::cli::Command &CommandLeft::GetCli()
{
    static tbaricault::cli::Command vCommand = tbaricault::cli::Command(false)
        .setName("gauche");
    return vCommand;
}

std::unique_ptr<Response> CommandLeft::Execute(std::queue<std::unique_ptr<Event>> &aEvents, Trantorian &aTrantorian)
{
    (void)aEvents;
    aTrantorian.Left();
    return std::make_unique<ResponseOk>();
}
