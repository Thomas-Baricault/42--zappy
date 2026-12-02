#include <iostream>

#include "AdvanceCommand.hpp"


const tbaricault::cli::Command &AdvanceCommand::GetCli()
{
    static tbaricault::cli::Command vCommand = tbaricault::cli::Command(false)
        .setName("avance");
    return vCommand;
}

// std::unique_ptr<Response> AdvanceCommand::Execute(Game &aGame, Trantorian &aTrantorian, std::queue<Event>& aEvents)
// {
//     (void)aGame;
//     (void)aTrantorian;
//     (void)aEvents;
//     return nullptr;
// }
