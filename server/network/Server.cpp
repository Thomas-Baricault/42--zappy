#include <iostream>
#include <memory>

#include "Server.hpp"


Server::Server(int aTime, const std::vector<std::string> &aTeams, const tbaricault::math::Vector2<int> &aSize)
    : tbaricault::sockets::tcp::Server<Client>(tbaricault::sockets::AddressFamily::IPv4)
    , mTime(aTime)
    , mGame(aTeams, aSize)
{
    if (aTime < 1)
        throw std::runtime_error("'time' has to be greater than 0");
    return;
}


Game &Server::GetGame() noexcept
{
    return this->mGame;
}

int Server::GenId() noexcept
{
    return this->mId++;
}

void Server::PushEvent(std::string aEvent)
{
    this->mEvents.push(std::move(aEvent));
    return;
}

bool Server::Run()
{
    while (tbaricault::sockets::tcp::Server<Client>::run(1000))
    {
        // TODO real t calculation
        for (auto &vClient : this->_clients)
            (*vClient).Run(*this, 1);
        while (!this->mEvents.empty())
        {
            for (auto &vClient : this->_clients)
                if ((*vClient).mType == Client::Type::Graphic)
                    (*vClient).send(this->mEvents.front());
            this->mEvents.pop();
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
    aClient.Parse(*this, aMessage);
    return;
}
