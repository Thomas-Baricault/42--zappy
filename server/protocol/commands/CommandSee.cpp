#include "../responses/ResponseString.hpp"
#include "CommandSee.hpp"


const tbaricault::cli::Command &CommandSee::GetCli()
{
    static tbaricault::cli::Command vCommand = tbaricault::cli::Command(false)
        .setName("voir");
    return vCommand;
}

std::unique_ptr<Response> CommandSee::Execute(std::queue<std::unique_ptr<Event>> &aEvents, Trantorian &aTrantorian)
{
    (void)aEvents;
    return std::make_unique<ResponseString>(aTrantorian.GetView());
}
