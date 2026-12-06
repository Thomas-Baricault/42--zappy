#include "Command.hpp"


const std::unordered_map<std::string, Command> &Command::All()
{
    static std::unordered_map<std::string, Command> vAll = []{
        std::vector<Command (*)()> vFactories = {
            Command::Advance,
            Command::Broadcast,
            Command::ConnectNbr,
            Command::Drop,
            Command::Fork,
            Command::Incantation,
            Command::Inventory,
            Command::Kick,
            Command::Left,
            Command::Right,
            Command::See,
            Command::Take
        };
        std::unordered_map<std::string, Command> vAll;
        for (auto vFactory : vFactories)
        {
            Command vCommand = vFactory();
            vAll.insert({vCommand.GetCommand().getName(), std::move(vCommand)});
        }
        return vAll;
    }();
    return vAll;
}

Command Command::Advance()
{
    return Command(
        tbaricault::cli::Command(false)
            .setName("avance"),
        7
    );
}

Command Command::Broadcast()
{
    return Command(
        tbaricault::cli::Command(false)
            .setName("broadcast")
            .add(tbaricault::cli::Positional<std::string>()
                .setName("message")),
        7
    );
}

Command Command::ConnectNbr()
{
    return Command(
        tbaricault::cli::Command(false)
            .setName("connect_nbr"),
        0
    );
}

Command Command::Drop()
{
    return Command(
        tbaricault::cli::Command(false)
            .setName("pose")
            .add(tbaricault::cli::Positional<std::string>()
                .setName("object")),
        7
    );
}

Command Command::Fork()
{
    return Command(
        tbaricault::cli::Command(false)
            .setName("fork"),
        42
    );
}

Command Command::Incantation()
{
    return Command(
        tbaricault::cli::Command(false)
            .setName("incantation"),
        300
    );
}

Command Command::Inventory()
{
    return Command(
        tbaricault::cli::Command(false)
            .setName("inventaire"),
        1
    );
}

Command Command::Kick()
{
    return Command(
        tbaricault::cli::Command(false)
            .setName("expulse"),
        7
    );
}

Command Command::Left()
{
    return Command(
        tbaricault::cli::Command(false)
            .setName("gauche"),
        7
    );
}

Command Command::Right()
{
    return Command(
        tbaricault::cli::Command(false)
            .setName("droite"),
        7
    );
}

Command Command::See()
{
    return Command(
        tbaricault::cli::Command(false)
            .setName("voir"),
        7
    );
}

Command Command::Take()
{
    return Command(
        tbaricault::cli::Command(false)
            .setName("prend")
            .add(tbaricault::cli::Positional<std::string>()
                .setName("object")),
        7
    );
}


Command::Command(tbaricault::cli::Command aCommand, int aDelay) noexcept
    : mCommand(std::move(aCommand))
{
    this->mDelay = aDelay == -1
        ? Command::All().at(this->mCommand.getName()).mDelay
        : aDelay;
    return;
}


Command::operator std::string() const
{
    return this->mCommand;
}

bool Command::IsReady() const noexcept
{
    return this->mDelay == 0;
}

const tbaricault::cli::Command &Command::GetCommand() const noexcept
{
    return this->mCommand;
}

int Command::Consume(int aTime) noexcept
{
    int vUsed = std::min(aTime, this->mDelay);
    this->mDelay -= vUsed;
    return aTime - vUsed;
}

