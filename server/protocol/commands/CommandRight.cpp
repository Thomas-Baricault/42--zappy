#include "../responses/ResponseOk.hpp"
#include "CommandRight.hpp"


const tbaricault::cli::Command &CommandRight::GetCli()
{
    static tbaricault::cli::Command vCommand = tbaricault::cli::Command(false)
        .setName("droite");
    return vCommand;
}

std::unique_ptr<Response> CommandRight::Execute(std::queue<std::unique_ptr<Event>> &aEvents, Trantorian &aTrantorian)
{
    (void)aEvents;
    aTrantorian.Right();
    return std::make_unique<ResponseOk>();
}
