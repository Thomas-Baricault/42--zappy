#include <tbaricault/uniconvert.hpp>

#include "../protocol/Response.hpp"
#include "Client.hpp"
#include "Server.hpp"


tbaricault::cli::Command &Client::AiCli()
{
    static tbaricault::cli::Command vCli = tbaricault::cli::Command(false)
        .add(std::move(Command::Advance().GetCommand()))
        .add(std::move(Command::Broadcast().GetCommand()))
        .add(std::move(Command::ConnectNbr().GetCommand()))
        .add(std::move(Command::Drop().GetCommand()))
        .add(std::move(Command::Fork().GetCommand()))
        .add(std::move(Command::Incantation().GetCommand()))
        .add(std::move(Command::Inventory().GetCommand()))
        .add(std::move(Command::Kick().GetCommand()))
        .add(std::move(Command::Left().GetCommand()))
        .add(std::move(Command::Right().GetCommand()))
        .add(std::move(Command::See().GetCommand()))
        .add(std::move(Command::Take().GetCommand()));
    return vCli;
}

tbaricault::cli::Command &Client::GraphicCli()
{
    static tbaricault::cli::Command vCli = tbaricault::cli::Command(false);
    return vCli;
}

void Client::Parse(Server &aServer, std::string &aMessage)
{
    this->mBuffer += aMessage;
    // TODO buffer max size
    while (*this)
    {
        std::size_t i = this->mBuffer.find('\n');
        if (i == std::string::npos)
            break;
        aMessage = this->mBuffer.substr(0, i);
        this->mBuffer.erase(0, i + 1);
        try
        {
            switch (this->mType)
            {
                case Type::Unknown:
                {
                    if (aMessage == "GRAPHIC")
                        this->mType = Type::Graphic;
                    else if (!aServer.GetGame().GetTeams().contains(aMessage))
                        this->close();
                    else
                    {
                        this->mType = Type::Ai;
                        this->mTrantorian = std::make_shared<Trantorian>(*this, aServer.GetGame(), aServer.GenId(), aMessage);
                        aServer.GetGame().Register(this->mTrantorian);
                        // TODO <nb-client>\n
                        this->send(tbaricault::uniconvert::convert<tbaricault::math::Vector2<int>, std::string>((*this->mTrantorian).GetPos()) + '\n');
                    }
                    break;
                }
                case Client::Type::Ai:
                case Client::Type::Graphic:
                {
                    tbaricault::cli::Context vContext(aMessage);
                    if (vContext.getArgc() == 0)
                    {
                        this->close();
                        break;
                    }
                    tbaricault::cli::Command &vCli = this->mType == Client::Type::Ai
                        ? Client::AiCli()
                        : Client::GraphicCli();
                    vCli.reset();
                    tbaricault::cli::Command &vCommand = vCli.parse(vContext);
                    if (this->mCommands.size() < 10)
                        this->mCommands.push(vCommand);
                    break;
                }
            }
        }
        catch (const tbaricault::cli::Command::ParsingError &)
        {
            this->close();
        }
    }
}

void Client::Run(Server &aServer, int aTime)
{
    while (aTime && !this->mCommands.empty())
    {
        Command &vCommand = this->mCommands.front();
        aTime = vCommand.Consume(aTime);
        if (vCommand.IsReady())
        {
            std::string vResponse = this->Execute(aServer, vCommand);
            this->mCommands.pop();
            if (!vResponse.empty())
                this->send(vResponse + '\n');
        }
    }
    return;
}

std::string Client::Execute(Server &aServer, const Command &aCommand)
{
    (void)aServer;
    const tbaricault::cli::Command &vCommand = aCommand.GetCommand();
    const std::string &vName = vCommand.getName();
    if (vName == "avance")
    {
        (*this->mTrantorian).Advance();
        return Response::Ok();
    }
    if (vName == "broadcast")
    {
        (*this->mTrantorian).Broadcast(vCommand.getArg("message"));
        return Response::Ok();
    }
    if (vName == "connect_nbr")
    {
        return "";
    }
    if (vName == "pose")
    {
        return (*this->mTrantorian).Drop(vCommand.getArg("object"))
            ? Response::Ok()
            : Response::Ko();
    }
    if (vName == "fork")
    {
        return "";
    }
    if (vName == "incantation")
    {
        return "";
    }
    if (vName == "inventaire")
        return (*this->mTrantorian).GetInventory();
    if (vName == "expulse")
    {
        (*this->mTrantorian).Kick();
        return Response::Ok();
    }
    if (vName == "gauche")
    {
        (*this->mTrantorian).Left();
        return Response::Ok();
    }
    if (vName == "droite")
    {
        (*this->mTrantorian).Right();
        return Response::Ok();
    }
    if (vName == "voir")
        return (*this->mTrantorian).GetView();
    if (vName == "prend")
    {
        return (*this->mTrantorian).Take(vCommand.getArg("object"))
            ? Response::Ok()
            : Response::Ko();
    }
    return "[ERROR]";
}
