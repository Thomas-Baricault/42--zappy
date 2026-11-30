#include "Server.hpp"


void Server::_handleConnect(Client &aClient)
{
    aClient.send("BIENVENUE\n");
    return;
}

void Server::_handleDisconnect(Client &aClient)
{
    (void)aClient;
    return;
}

void Server::_handleMessage(Client &aClient, std::string &aMessage)
{
    (void)aClient;
    (void)aMessage;
    return;
}
