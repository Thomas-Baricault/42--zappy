#include <chrono>
#include <vector>

#include "../game/Egg.hpp"
#include "../game/Map.hpp"
#include "../game/Trantorian.hpp"
#include "../protocol/Response.hpp"
#include "Server.hpp"


std::unique_ptr<Server> Server::mInstance = nullptr;

std::atomic<bool> Server::mRunning = true;

void Server::_handleConnect(Client &aClient)
{
    aClient.send(Response::Welcome());
    return;
}

void Server::_handleDisconnect(Client &aClient)
{
    aClient.Destroy();
    tbaricault::sockets::tcp::Server<Client>::_handleDisconnect(aClient);
    return;
}

void Server::_handleMessage(Client &aClient, std::string &aMessage)
{
    aClient.Parse(aMessage);
    return;
}

Server &Server::New(int aTime)
{
    Server::mInstance = std::make_unique<Server>(aTime);
    return Server::Instance();
}

Server &Server::Instance()
{
    return *Server::mInstance;
}

void Server::Interrupt()
{
    Server::mRunning = false;
    return;
}

int Server::Sgt(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    aCommand.getData<Client>()->send(Server::Instance().Sgt());
    return 0;
}

int Server::Sst(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    int vTime = aCommand.getArg<tbaricault::cli::Positional<int>>("T");
    if (vTime < 1)
        throw std::runtime_error("'T' has to be greater than 0");
    Server::Instance().mTime = vTime;
    aCommand.getData<Client>()->send(Server::Instance().Sgt());
    return 0;
}


Server::Server(int aTime)
    : tbaricault::sockets::tcp::Server<Client>(tbaricault::sockets::AddressFamily::IPv4)
    , mTime(aTime)
{
    if (aTime < 1)
        throw std::runtime_error("'time' has to be greater than 0");
    return;
}


void Server::PushEvent(const std::string &aEvent)
{
    this->mEvents.push(aEvent);
    return;
}

bool Server::Run()
{
    int vWait = 0;
    int vTimeUnit = mTime;
    auto vTime = std::chrono::steady_clock::now();
    while (Server::mRunning && tbaricault::sockets::tcp::Server<Client>::run(vWait))
    {
        auto vNow = std::chrono::steady_clock::now();
        if (vTimeUnit != mTime)
        {
            vTimeUnit = mTime;
            vTime = vNow;
        }
        auto vResolution = std::chrono::duration_cast<std::chrono::steady_clock::duration>(
            std::chrono::duration<double>(1.0 / vTimeUnit)
        );
        auto vDelta = vNow - vTime;
        int vCount = static_cast<int>(vDelta / vResolution);
        if (vCount == 0)
        {
            vWait = std::max(
                static_cast<int>(std::chrono::duration_cast<std::chrono::milliseconds>(vResolution - vDelta).count()),
                0
            );
        }
        else
        {
            vTime += vResolution * vCount;
            std::vector<Egg *> vEggs;
            for (const auto &[_, vEgg] : Egg::mAll)
                vEggs.push_back(&*vEgg);
            for (auto vEgg : vEggs)
                vEgg->Run(vCount);
            for (auto &vClient : this->_clients)
                if (Server::mRunning)
                    vClient->Run(vCount);
            this->mTicksUntilReplenish -= vCount;
            if (this->mTicksUntilReplenish <= 0)
            {
                Map::Instance().Replenish();
                this->mTicksUntilReplenish = 126;
            }
            while (!this->mEvents.empty())
            {
                for (auto &vClient : this->_clients)
                    if (vClient->mType == Client::Type::Graphic)
                        vClient->send(this->mEvents.front());
                this->mEvents.pop();
            }
            vWait = 0;
        }
    }
    this->close();
    return false;
}

Command Server::Sgt() const
{
    return Command(Command::Sgt())
        .SetArg("T", this->mTime);
}
