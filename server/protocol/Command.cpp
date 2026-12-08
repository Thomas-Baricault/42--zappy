#include "../game/Trantorian.hpp"
#include "Command.hpp"


const std::unordered_map<std::string, const Command *> &Command::All()
{
    static std::unordered_map<std::string, const Command *> vAll = []{
        std::vector<const Command &(*)()> vFactories = {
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
        std::unordered_map<std::string, const Command *> vAll;
        for (auto vFactory : vFactories)
        {
            Command vCommand = vFactory();
            vAll.insert({vCommand.GetCommand().getName(), &vCommand});
        }
        return vAll;
    }();
    return vAll;
}

const Command &Command::Advance()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setCallback(Trantorian::Advance)
            .setName("avance"),
        7
    );
    return vInstance;
}

const Command &Command::Broadcast()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setCallback(Trantorian::Broadcast)
            .setName("broadcast")
            .add(tbaricault::cli::Positional<std::string>()
                .setName("texte")),
        7
    );
    return vInstance;
}

const Command &Command::ConnectNbr()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setCallback(Trantorian::ConnectNbr)
            .setName("connect_nbr"),
        0
    );
    return vInstance;
}

const Command &Command::Drop()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setCallback(Trantorian::Drop)
            .setName("pose")
            .add(tbaricault::cli::Positional<std::string>()
                .setName("object")),
        7
    );
    return vInstance;
}

const Command &Command::Fork()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setCallback(Trantorian::Fork)
            .setName("fork"),
        42
    );
    return vInstance;
}

const Command &Command::Incantation()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setCallback(Trantorian::Incantation)
            .setName("incantation"),
        300
    );
    return vInstance;
}

const Command &Command::Inventory()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setCallback(Trantorian::Inventory)
            .setName("inventaire"),
        1
    );
    return vInstance;
}

const Command &Command::Kick()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setCallback(Trantorian::Kick)
            .setName("expulse"),
        7
    );
    return vInstance;
}

const Command &Command::Left()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setCallback(Trantorian::Left)
            .setName("gauche"),
        7
    );
    return vInstance;
}

const Command &Command::Right()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setCallback(Trantorian::Right)
            .setName("droite"),
        7
    );
    return vInstance;
}

const Command &Command::See()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setCallback(Trantorian::See)
            .setName("voir"),
        7
    );
    return vInstance;
}

const Command &Command::Take()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setCallback(Trantorian::Take)
            .setName("prend")
            .add(tbaricault::cli::Positional<std::string>()
                .setName("object")),
        7
    );
    return vInstance;
}


Command::Command(tbaricault::cli::Command aCommand, int aDelay) noexcept
    : mCommand(std::move(aCommand))
{
    this->mDelay = aDelay == -1
        ? Command::All().at(this->mCommand.getName())->mDelay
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
    return vUsed;
}

