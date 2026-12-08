#include <tbaricault/math.hpp>
#include <tbaricault/uniconvert.hpp>

#include "../game/Map.hpp"
#include "../game/Team.hpp"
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

void Client::Parse(std::string &aMessage)
{
    try
    {
        this->mBuffer += aMessage;
        if (this->mBuffer.size() > Client::mMaxBufferSize)
            this->close();
        while (*this)
        {
            std::size_t i = this->mBuffer.find('\n');
            if (i == std::string::npos)
                break;
            aMessage = this->mBuffer.substr(0, i);
            this->mBuffer.erase(0, i + 1);
            switch (this->mType)
            {
                case Type::Unknown:
                {
                    if (aMessage == "GRAPHIC")
                        this->mType = Type::Graphic;
                    else
                    {
                        this->mType = Type::Ai;
                        Team &vTeam = *Team::mAll.at(aMessage);
                        this->mTrantorian = vTeam.Register();
                        this->send(
                            tbaricault::uniconvert::convert<
                                int,
                                std::string
                            >(vTeam.GetFree()) + '\n'
                        );
                        this->send(
                            tbaricault::uniconvert::convert<
                                tbaricault::math::Vector2<int>,
                                std::string
                            >(Map::Instance().GetSize()) + '\n'
                        );
                    }
                    break;
                }
                case Client::Type::Ai:
                case Client::Type::Graphic:
                {
                    if (this->mCommands.size() == 10)
                        break;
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
                    this->mCommands.push(vCli.parse(vContext));
                    break;
                }
            }
        }
    }
    catch (const std::bad_alloc &e)
    {
        throw e;
    }
    catch (const std::exception &)
    {
        this->close();
    }
}

void Client::Run(int aTime)
{
    while (aTime && !this->mCommands.empty())
    {
        Command &vCommand = this->mCommands.front();
        int vUsed = vCommand.Consume(aTime);
        aTime -= vUsed;
        if (!this->mTrantorian->Run(vUsed))
        {
            this->send("mort");
            this->close();
            break;
        }
        if (vCommand.IsReady())
        {
            // std::string vResponse = this->Execute(vCommand);
            // this->mCommands.pop();
            // if (!vResponse.empty())
            //     this->send(vResponse + '\n');
        }
    }
    return;
}

// std::string Client::Execute(Server &aServer, const Command &aCommand)
// {
    // (void)aServer;
    // const tbaricault::cli::Command &vCommand = aCommand.GetCommand();
    // const std::string &vName = vCommand.getName();
    // if (vName == "avance")
    // {
    //     (*this->mTrantorian).Advance();
    //     return Response::Ok();
    // }
    // if (vName == "broadcast")
    // {
    //     (*this->mTrantorian).Broadcast(vCommand.getArg("message"));
    //     return Response::Ok();
    // }
    // if (vName == "connect_nbr")
    // {
    //     return "";
    // }
    // if (vName == "pose")
    // {
    //     return (*this->mTrantorian).Drop(vCommand.getArg("object"))
    //         ? Response::Ok()
    //         : Response::Ko();
    // }
    // if (vName == "fork")
    // {
    //     return "";
    // }
    // if (vName == "incantation")
    // {
    //     return "";
    // }
    // if (vName == "inventaire")
    //     return (*this->mTrantorian).GetInventory();
    // if (vName == "expulse")
    // {
    //     (*this->mTrantorian).Kick();
    //     return Response::Ok();
    // }
    // if (vName == "gauche")
    // {
    //     (*this->mTrantorian).Left();
    //     return Response::Ok();
    // }
    // if (vName == "droite")
    // {
    //     (*this->mTrantorian).Right();
    //     return Response::Ok();
    // }
    // if (vName == "voir")
    //     return (*this->mTrantorian).GetView();
    // if (vName == "prend")
    // {
    //     return (*this->mTrantorian).Take(vCommand.getArg("object"))
    //         ? Response::Ok()
    //         : Response::Ko();
    // }
    // return "[ERROR]";
// }
