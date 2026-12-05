#include "../responses/ResponseOk.hpp"
#include "CommandAdvance.hpp"


const tbaricault::cli::Command &CommandAdvance::GetCli()
{
    static tbaricault::cli::Command vCommand = tbaricault::cli::Command(false)
        .setName("avance");
    return vCommand;
}

std::unique_ptr<Response> CommandAdvance::Execute(std::queue<std::unique_ptr<Event>> &aEvents, Trantorian &aTrantorian)
{
    (void)aEvents;
    aTrantorian.Advance();
    return std::make_unique<ResponseOk>();
}
