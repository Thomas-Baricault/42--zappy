#include "../responses/ResponseKo.hpp"
#include "../responses/ResponseOk.hpp"
#include "CommandDrop.hpp"


const tbaricault::cli::Command &CommandDrop::GetCli()
{
    static tbaricault::cli::Command vCommand = tbaricault::cli::Command(false)
        .setName("pose")
        .add(tbaricault::cli::Positional<std::string>()
            .setName("object"));
    return vCommand;
}

std::unique_ptr<Response> CommandDrop::Execute(std::queue<std::unique_ptr<Event>> &aEvents, Trantorian &aTrantorian)
{
    (void)aEvents;
    if (aTrantorian.Drop(this->mCommand.getArg("object")))
        return std::make_unique<ResponseOk>();
    else
        return std::make_unique<ResponseKo>();
}
