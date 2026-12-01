#include "../protocol/commands/AiCommand.hpp"
#include "../utils/NullBuffer.hpp"
#include "Server.hpp"


Server::Server(tbaricault::sockets::AddressFamily aFamily)
    : tbaricault::sockets::tcp::Server<Client>(aFamily)
    , mAiCli(false)
    , mGraphicCli(false)
{
    for (const auto &[_, data] : AiCommand::GetAll())
        this->mAiCli.add(data.second);
    return;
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
    if (aMessage.empty())
        return;
    tbaricault::cli::Context context(aMessage);
    context.setOut(NullBuffer::mStream);
    context.setErr(NullBuffer::mStream);
    try
    {
        this->mAiCli.reset();
        auto command = this->mAiCli.parse(context);
        if (!AiCommand::GetAll().contains(command.getName()))
            this->_handleDisconnect(aClient);
        aClient.PushCommand(AiCommand::GetAll().at(command.getName()).first(command));
    }
    catch (const tbaricault::cli::Command::ParsingError &)
    {
        this->_handleDisconnect(aClient);
    }
    return;
}
