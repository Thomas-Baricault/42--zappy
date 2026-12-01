#include "AdvanceCommand.hpp"


std::unique_ptr<AiCommand> AdvanceCommand::NewInstance(tbaricault::cli::Command &)
{
    return std::make_unique<AdvanceCommand>(7);
}

tbaricault::cli::Command &AdvanceCommand::GetCli()
{
    static tbaricault::cli::Command vCommand = tbaricault::cli::Command(false)
        .setName("avance");
    return vCommand;
}
