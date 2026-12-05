#include "../responses/ResponseString.hpp"
#include "CommandInventory.hpp"


const tbaricault::cli::Command &CommandInventory::GetCli()
{
    static tbaricault::cli::Command vCommand = tbaricault::cli::Command(false)
        .setName("inventaire");
    return vCommand;
}

std::unique_ptr<Response> CommandInventory::Execute(std::queue<std::unique_ptr<Event>> &aEvents, Trantorian &aTrantorian)
{
    (void)aEvents;
    return std::make_unique<ResponseString>(aTrantorian.GetInventory());
}
