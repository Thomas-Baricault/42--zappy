#include "AdvanceCommand.hpp"
#include "BaseCommand.hpp"


BaseCommand::Data BaseCommand::mAiCommands = BaseCommand::GetData<
    AdvanceCommand
>();

BaseCommand::Data BaseCommand::mGraphicCommands = BaseCommand::GetData<
>();

BaseCommand::BaseCommand(int aDelay, tbaricault::cli::Command aCommand) noexcept
    : mDelay(aDelay)
    , mCommand(std::move(aCommand))
{
    return;
}

BaseCommand::operator std::string() const
{
    return this->mCommand;
}

bool BaseCommand::IsReady() const noexcept
{
    return this->mDelay == 0;
}

int BaseCommand::Consume(int aTime) noexcept
{
    int vUsed = std::min(aTime, this->mDelay);
    this->mDelay -= vUsed;
    return aTime - vUsed;
}
