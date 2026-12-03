#include "AdvanceCommand.hpp"


const tbaricault::cli::Command &AdvanceCommand::GetCli()
{
    static tbaricault::cli::Command vCommand = tbaricault::cli::Command(false)
        .setName("avance");
    return vCommand;
}

std::unique_ptr<Response> AdvanceCommand::Execute(std::queue<std::unique_ptr<Event>> &aEvents, Game &aGame, Trantorian &aTrantorian)
{
    (void)aEvents;
    (void)aGame;
    (void)aTrantorian;
    return nullptr;
}
