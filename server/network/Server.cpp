#include <iostream>

#include "../protocol/commands/BaseCommand.hpp"
#include "Server.hpp"


Server::Server(int aTime)
    : tbaricault::sockets::tcp::Server<Client>(tbaricault::sockets::AddressFamily::IPv4)
    , mTime(aTime)
    , mAiCli(false)
    , mGraphicCli(false)
{
    for (const auto &[_, data] : BaseCommand::mAiCommands)
        this->mAiCli.add(data.second());
    for (const auto &[_, data] : BaseCommand::mGraphicCommands)
        this->mGraphicCli.add(data.second());
    return;
}


bool Server::run()
{
    while (tbaricault::sockets::tcp::Server<Client>::run())
        ;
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
    std::string vMessage = aClient.Parse(aMessage);
    std::cout << "in: " << vMessage << std::endl;
    tbaricault::cli::Context context(vMessage);
    if (context.getArgc() == 0)
        std::cout << "[No data]" << std::endl;
    if (context.getArgc() == 0)
        return;
    try
    {
        this->mAiCli.reset();
        auto command = this->mAiCli.parse(context);
        std::cout << "out: " << command.getName() << std::endl;
        aClient.PushCommand(BaseCommand::mAiCommands.at(command.getName()).first(command));
    }
    catch (const tbaricault::cli::Command::ParsingError &)
    {
        std::cout << "[Error while parsing]" << std::endl;
        // this->_handleDisconnect(aClient);
    }
    return;
}
