#include "AdvanceCommand.hpp"
#include "AiCommand.hpp"


AiCommand::AiCommand(int aDelay)
    : mDelay(aDelay)
{
    return;
}


const AiCommand::Data &AiCommand::GetAll()
{
    static Data vAll = {
        {AdvanceCommand::GetCli().getName(), {AdvanceCommand::NewInstance, AdvanceCommand::GetCli()}},
    };
    return vAll;
}
