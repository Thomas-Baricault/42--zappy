#pragma once

#include <queue>
#include <string>
#include <tbaricault/sockets.hpp>

#include "Client.hpp"


// TODO don't use fnctl
class Server final
    : public tbaricault::sockets::tcp::Server<Client>
{
    private :
        int mTime;
        std::queue<std::string> mEvents;

    protected :
        virtual void _handleConnect(Client &aClient) override;
        virtual void _handleDisconnect(Client &aClient) override;
        virtual void _handleMessage(Client &aClient, std::string &aMessage) override;

    public :
        Server() noexcept = delete;
        Server(const Server &) = delete;
        Server(Server &&aOther) noexcept = default;
        Server(int aTime);

        virtual ~Server() noexcept = default;

        Server &operator=(const Server &) = delete;
        Server &operator=(Server &&) noexcept = delete;

        void PushEvent(const std::string &aEvent);

        bool Run();
};
