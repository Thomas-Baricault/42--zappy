#include <iostream>

#include "AdvanceCommand.hpp"


std::unique_ptr<AiCommand> AdvanceCommand::NewInstance(tbaricault::cli::Command &)
{
    std::cout << "out: advance" << std::endl;
    return std::make_unique<AdvanceCommand>(7);
}

const tbaricault::cli::Command &AdvanceCommand::GetCli()
{
    static tbaricault::cli::Command vCommand = tbaricault::cli::Command(false)
        .setName("avance");
    return vCommand;
}

// Response AdvanceCommand::Execute(Game &aGame, Trantorian &aTrantorian, std::queue<Event>& aEvents)
// {
//     (void)aGame;
//     (void)aTrantorian;
//     return;
// }
