#pragma once

#include <tbaricault/cli.hpp>
#include <tbaricault/sockets.hpp>

#include "Client.hpp"
#include "../game/Game.hpp"


class Server
    : public tbaricault::sockets::tcp::Server<Client>
{
    private :
        int mTime;
        tbaricault::cli::Command mAiCli;
        tbaricault::cli::Command mGraphicCli;
        Game mGame;

    protected :
        virtual void _handleConnect(Client &aClient) override;
        virtual void _handleDisconnect(Client &aClient) override;
        virtual void _handleMessage(Client &aClient, std::string &aMessage) override;

    public :
        Server() noexcept = default;
        Server(const Server &) = delete;
        Server(Server &&aOther) noexcept = default;
        Server(int aTime);

        virtual ~Server() noexcept = default;

        Server &operator=(const Server &) = delete;
        Server &operator=(Server &&aOther) noexcept = default;

        bool run();
};
