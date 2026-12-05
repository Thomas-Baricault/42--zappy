#include "../responses/ResponseKo.hpp"
#include "../responses/ResponseOk.hpp"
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
    if (aTrantorian.Take(this->mCommand.getArg("object")))
        return std::make_unique<ResponseOk>();
    else
        return std::make_unique<ResponseKo>();
}
