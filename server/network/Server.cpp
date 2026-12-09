#include <chrono>
#include <vector>

#include "../game/Egg.hpp"
#include "../game/Trantorian.hpp"
#include "../protocol/Command.hpp"
#include "../protocol/Response.hpp"
#include "Server.hpp"


std::unique_ptr<Server> Server::mInstance = nullptr;

void Server::_handleConnect(Client &aClient)
{
    aClient.send(Response::Welcome());
    aClient.mServer = this;
    return;
}

void Server::_handleDisconnect(Client &aClient)
{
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

int Server::Sgt(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    aCommand.getData<Client>()->send(
        Command(Command::Sgt())
            .SetArg<int>("T", Server::Instance().mTime)
    );
    return 0;
}

int Server::Sst(const tbaricault::cli::Context &, const tbaricault::cli::Command &aCommand)
{
    int vTime = aCommand.getArg<tbaricault::cli::Positional<int>>("T");
    if (vTime < 1)
        throw std::runtime_error("'T' has to be greater than 0");
    Server::Instance().mTime = vTime;
    aCommand.getData<Client>()->send(
        Command(Command::Sgt())
            .SetArg<int>("T", Server::Instance().mTime)
    );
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
    auto vResolution = std::chrono::duration_cast<std::chrono::steady_clock::duration>(
        std::chrono::duration<double>(1.0 / mTime)
    );
    auto vTime = std::chrono::steady_clock::now();
    while (tbaricault::sockets::tcp::Server<Client>::run(vWait))
    {
        auto vDelta = std::chrono::steady_clock::now() - vTime;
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
            std::vector<Trantorian *> vTrantorians;
            for (const auto &[_, vTrantorian] : Trantorian::mAll)
                if (vTrantorian->mClient == nullptr)
                    vTrantorians.push_back(&*vTrantorian);
            for (auto vEgg : vEggs)
                vEgg->Run(vCount);
            for (auto vTrantorian : vTrantorians)
                vTrantorian->Run(vCount);
            for (auto &vClient : this->_clients)
            {
                if (vClient->mTrantorian)
                    vClient->mTrantorian->Run(vCount);
                else
                    vClient->Run(vCount);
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
    return false;
}
