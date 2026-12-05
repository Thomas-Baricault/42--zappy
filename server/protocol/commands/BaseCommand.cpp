#include "BaseCommand.hpp"
#include "CommandAdvance.hpp"
#include "CommandBroadcast.hpp"
#include "CommandConnectNbr.hpp"
#include "CommandDrop.hpp"
#include "CommandFork.hpp"
#include "CommandIncantation.hpp"
#include "CommandInventory.hpp"
#include "CommandKick.hpp"
#include "CommandLeft.hpp"
#include "CommandRight.hpp"
#include "CommandSee.hpp"
#include "CommandTake.hpp"


BaseCommand::Data BaseCommand::mAiCommands = BaseCommand::GetData<
    CommandAdvance,
    CommandBroadcast,
    CommandConnectNbr,
    CommandDrop,
    CommandFork,
    CommandIncantation,
    CommandInventory,
    CommandKick,
    CommandLeft,
    CommandRight,
    CommandSee,
    CommandTake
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
