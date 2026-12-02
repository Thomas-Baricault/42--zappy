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
    return static_cast<std::string>(this->mCommand);
}
