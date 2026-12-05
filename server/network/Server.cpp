#include <iostream>
#include <memory>

#include "../protocol/commands/BaseCommand.hpp"
#include "../protocol/events/Event.hpp"
#include "Server.hpp"


Server::Server(int aTime, const std::vector<std::string> &aTeams, const tbaricault::math::Vector2<int> &aSize)
    : tbaricault::sockets::tcp::Server<Client>(tbaricault::sockets::AddressFamily::IPv4)
    , mAiCli(false)
    , mGraphicCli(false)
    , mTime(aTime)
    , mGame(aTeams, aSize)
{
    for (const auto &[_, vData] : BaseCommand::mAiCommands)
        this->mAiCli.add(vData.second());
    for (const auto &[_, vData] : BaseCommand::mGraphicCommands)
        this->mGraphicCli.add(vData.second());
    if (aTime < 1)
        throw std::runtime_error("'time' has to be greater than 0");
    return;
}


bool Server::Run()
{
    std::queue<std::unique_ptr<Event>> vEvents;
    while (tbaricault::sockets::tcp::Server<Client>::run())
    {
        for (auto &vClient : this->_clients)
            (*vClient).Run(vEvents, 1);
        while (!vEvents.empty())
        {
            for (auto &vClient : this->_clients)
                if ((*vClient).mType == Client::Type::Graphic)
                    (*vClient).send(*vEvents.front());
            vEvents.pop();
        }
    }
    return false;
}

void Server::_handleConnect(Client &aClient)
{
    aClient.send("BIENVENUE\n");
    return;
}

void Server::_handleDisconnect(Client &aClient)
{
    tbaricault::sockets::tcp::Server<Client>::_handleDisconnect(aClient);
    return;
}

void Server::_handleMessage(Client &aClient, std::string &aMessage)
{
    std::string vMessage;
    while (aClient.Parse(aMessage, vMessage))
    {
        aMessage.clear();
        try
        {
            switch (aClient.mType)
            {
                case Client::Type::Unknown:
                {
                    if (vMessage == "GRAPHIC")
                        aClient.InitGraphic(this->mGame);
                    else
                        aClient.InitAi(this->mGame, vMessage);
                    break;
                }
                case Client::Type::Ai:
                case Client::Type::Graphic:
                {
                    tbaricault::cli::Context vContext(vMessage);
                    if (vContext.getArgc() == 0)
                    {
                        std::cerr << "[No data]" << std::endl;
                        break;
                    }
                    if (aClient.mType == Client::Type::Ai)
                    {
                        this->mAiCli.reset();
                        tbaricault::cli::Command &vCommand = this->mAiCli.parse(vContext);
                        aClient.PushCommand(BaseCommand::mAiCommands.at(vCommand.getName()).first(vCommand));
                    }
                    else
                    {
                        this->mGraphicCli.reset();
                        tbaricault::cli::Command &vCommand = this->mGraphicCli.parse(vContext);
                        aClient.PushCommand(BaseCommand::mGraphicCommands.at(vCommand.getName()).first(vCommand));
                    }
                    break;
                }
            }
        }
        catch (const tbaricault::cli::Command::ParsingError &)
        {
            std::cerr << "[Error while parsing]" << std::endl;
        }
    }
    return;
}
