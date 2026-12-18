#include "../game/Direction.hpp"
#include "../game/Item.hpp"
#include "../game/Map.hpp"
#include "../game/Team.hpp"
#include "../game/Trantorian.hpp"
#include "../network/Server.hpp"
#include "Command.hpp"


const std::unordered_map<std::string, const Command *> &Command::All()
{
    static std::unordered_map<std::string, const Command *> vAll = []{
        std::vector<const Command *> vCommands = {
            &Command::Advance(),
            &Command::Broadcast(),
            &Command::ConnectNbr(),
            &Command::TeamStatus(),
            &Command::Drop(),
            &Command::Fork(),
            &Command::ForkEnd(),
            &Command::Incantation(),
            &Command::IncantationEnd(),
            &Command::Inventory(),
            &Command::Kick(),
            &Command::Left(),
            &Command::Right(),
            &Command::See(),
            &Command::SurvivalStatus(),
            &Command::Take(),
            &Command::Bct(),
            &Command::Ebo(),
            &Command::Edi(),
            &Command::Eht(),
            &Command::Enw(),
            &Command::Mct(),
            &Command::Mgn(),
            &Command::Mrz(),
            &Command::Msz(),
            &Command::Pbc(),
            &Command::Pdi(),
            &Command::Pdr(),
            &Command::Pex(),
            &Command::Pfk(),
            &Command::Pgt(),
            &Command::Pic(),
            &Command::Pie(),
            &Command::Pin(),
            &Command::Plv(),
            &Command::Pnw(),
            &Command::Ppo(),
            &Command::Sbp(),
            &Command::Seg(),
            &Command::Sgt(),
            &Command::Smg(),
            &Command::Sst(),
            &Command::Suc(),
            &Command::Tna()
        };
        std::unordered_map<std::string, const Command *> vAll;
        for (auto vCommand : vCommands)
            vAll.insert({vCommand->GetCommand().getName(), vCommand});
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

const Command &Command::TeamStatus()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setCallback(Team::Status)
            .setName("team_status"),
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
        0
    );
    return vInstance;
}

const Command &Command::ForkEnd()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setCallback(Trantorian::ForkEnd)
            .setName("forkEnd"),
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
        0
    );
    return vInstance;
}

const Command &Command::IncantationEnd()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setCallback(Trantorian::IncantationEnd)
            .setName("incantationEnd"),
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

const Command &Command::SurvivalStatus()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setCallback(Trantorian::SurvivalStatus)
            .setName("survival_status"),
        0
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

const Command &Command::Bct()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setCallback(Map::Bct)
            .setName("bct")
            .add(tbaricault::cli::Positional<int>()
                .setName("X"))
            .add(tbaricault::cli::Positional<int>()
                .setName("Y"))
            .add(tbaricault::cli::Variadic<int>()
                .setName("q")),
        0
    );
    return vInstance;
}

const Command &Command::Ebo()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setName("ebo")
            .add(tbaricault::cli::Positional<int>()
                .setName("e")),
        0
    );
    return vInstance;
}

const Command &Command::Edi()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setName("edi")
            .add(tbaricault::cli::Positional<int>()
                .setName("e")),
        0
    );
    return vInstance;
}

const Command &Command::Eht()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setName("eht")
            .add(tbaricault::cli::Positional<int>()
                .setName("e")),
        0
    );
    return vInstance;
}

const Command &Command::Enw()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setName("enw")
            .add(tbaricault::cli::Positional<int>()
                .setName("e"))
            .add(tbaricault::cli::Positional<int>()
                .setName("n"))
            .add(tbaricault::cli::Positional<int>()
                .setName("X"))
            .add(tbaricault::cli::Positional<int>()
                .setName("Y")),
        0
    );
    return vInstance;
}

const Command &Command::Mct()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setCallback(Map::Mct)
            .setName("mct"),
        0
    );
    return vInstance;
}

const Command &Command::Mgn()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setCallback(Map::Mgn)
            .setName("mgn"),
        0
    );
    return vInstance;
}

const Command &Command::Mrz()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setCallback(Map::Mrz)
            .setName("mrz")
            .add(tbaricault::cli::Positional<int>()
                .setName("X"))
            .add(tbaricault::cli::Positional<int>()
                .setName("Y")),
        0
    );
    return vInstance;
}

const Command &Command::Msz()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setCallback(Map::Msz)
            .setName("msz")
            .add(tbaricault::cli::Positional<int>()
                .setName("X")
                .setDefault(0))
            .add(tbaricault::cli::Positional<int>()
                .setName("Y")
                .setDefault(0)),
        0
    );
    return vInstance;
}

const Command &Command::Pbc()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setName("pbc")
            .add(tbaricault::cli::Positional<int>()
                .setName("n"))
            .add(tbaricault::cli::Positional<std::string>()
                .setName("M")),
        0
    );
    return vInstance;
}

const Command &Command::Pdi()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setName("pdi")
            .add(tbaricault::cli::Positional<int>()
                .setName("n")),
        0
    );
    return vInstance;
}

const Command &Command::Pdr()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setName("pdr")
            .add(tbaricault::cli::Positional<int>()
                .setName("n"))
            .add(tbaricault::cli::Positional<Item>()
                .setName("i")),
        0
    );
    return vInstance;
}

const Command &Command::Pex()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setName("pex")
            .add(tbaricault::cli::Positional<int>()
                .setName("n")),
        0
    );
    return vInstance;
}

const Command &Command::Pfk()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setName("pfk")
            .add(tbaricault::cli::Positional<int>()
                .setName("n")),
        0
    );
    return vInstance;
}

const Command &Command::Pgt()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setName("pgt")
            .add(tbaricault::cli::Positional<int>()
                .setName("n"))
            .add(tbaricault::cli::Positional<Item>()
                .setName("i")),
        0
    );
    return vInstance;
}

const Command &Command::Pic()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setName("pic")
            .add(tbaricault::cli::Positional<int>()
                .setName("X"))
            .add(tbaricault::cli::Positional<int>()
                .setName("Y"))
            .add(tbaricault::cli::Positional<int>()
                .setName("L"))
            .add(tbaricault::cli::Variadic<int>()
                .setName("n")),
        0
    );
    return vInstance;
}

const Command &Command::Pie()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setName("pie")
            .add(tbaricault::cli::Positional<int>()
                .setName("X"))
            .add(tbaricault::cli::Positional<int>()
                .setName("Y"))
            .add(tbaricault::cli::Positional<int>()
                .setName("R")),
        0
    );
    return vInstance;
}

const Command &Command::Pin()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setCallback(Trantorian::Pin)
            .setName("pin")
            .add(tbaricault::cli::Positional<int>()
                .setName("n"))
            .add(tbaricault::cli::Positional<int>()
                .setName("X")
                .setDefault(0))
            .add(tbaricault::cli::Positional<int>()
                .setName("Y")
                .setDefault(0))
            .add(tbaricault::cli::Variadic<int>()
                .setName("q")),
        0
    );
    return vInstance;
}

const Command &Command::Plv()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setCallback(Trantorian::Plv)
            .setName("plv")
            .add(tbaricault::cli::Positional<int>()
                .setName("n"))
            .add(tbaricault::cli::Positional<int>()
                .setName("L")
                .setDefault(0)),
        0
    );
    return vInstance;
}

const Command &Command::Pnw()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setName("pnw")
            .add(tbaricault::cli::Positional<int>()
                .setName("n"))
            .add(tbaricault::cli::Positional<int>()
                .setName("X"))
            .add(tbaricault::cli::Positional<int>()
                .setName("Y"))
            .add(tbaricault::cli::Positional<Direction>()
                .setName("O"))
            .add(tbaricault::cli::Positional<int>()
                .setName("L"))
            .add(tbaricault::cli::Positional<std::string>()
                .setName("N")),
        0
    );
    return vInstance;
}

const Command &Command::Ppo()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setCallback(Trantorian::Ppo)
            .setName("ppo")
            .add(tbaricault::cli::Positional<int>()
                .setName("n"))
            .add(tbaricault::cli::Positional<int>()
                .setName("X")
                .setDefault(0))
            .add(tbaricault::cli::Positional<int>()
                .setName("Y")
                .setDefault(0))
            .add(tbaricault::cli::Positional<Direction>()
                .setName("O")
                .setDefault(Direction())),
        0
    );
    return vInstance;
}

const Command &Command::Sbp()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setName("sbp"),
        0
    );
    return vInstance;
}

const Command &Command::Seg()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setName("seg")
            .add(tbaricault::cli::Positional<std::string>()
                .setName("N")),
        0
    );
    return vInstance;
}

const Command &Command::Sgt()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setCallback(Server::Sgt)
            .setName("sgt")
            .add(tbaricault::cli::Positional<int>()
                .setName("T")
                .setDefault(0)),
        0
    );
    return vInstance;
}

const Command &Command::Smg()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setName("smg")
            .add(tbaricault::cli::Positional<std::string>()
                .setName("M")),
        0
    );
    return vInstance;
}

const Command &Command::Sst()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setCallback(Server::Sst)
            .setName("sst")
            .add(tbaricault::cli::Positional<int>()
                .setName("T")),
        0
    );
    return vInstance;
}

const Command &Command::Suc()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setName("suc"),
        0
    );
    return vInstance;
}

const Command &Command::Tna()
{
    static Command vInstance(
        tbaricault::cli::Command(false)
            .setCallback(Team::Tna)
            .setName("tna")
            .add(tbaricault::cli::Positional<std::string>()
                .setName("N")
                .setDefault("")),
        0
    );
    return vInstance;
}


Command::Command(tbaricault::cli::Command aCommand, int aDelay)
    : mCommand(std::move(aCommand))
{
    this->mDelay = aDelay == -1
        ? Command::All().at(this->mCommand.getName())->mDelay
        : aDelay;
    return;
}


Command::operator std::string() const
{
    return static_cast<std::string>(this->mCommand) + '\n';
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

