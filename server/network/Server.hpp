#pragma once

#include <tbaricault/cli.hpp>
#include <tbaricault/sockets.hpp>
#include <vector>

#include "Client.hpp"
#include "../game/Game.hpp"


class Server
    : public tbaricault::sockets::tcp::Server<Client>
{
    private :
        tbaricault::cli::Command mAiCli;
        tbaricault::cli::Command mGraphicCli;
        int mTime;
        Game mGame;

    protected :
        virtual void _handleConnect(Client &aClient) override;
        virtual void _handleDisconnect(Client &aClient) override;
        virtual void _handleMessage(Client &aClient, std::string &aMessage) override;

    public :
        Server() noexcept = default;
        Server(const Server &) = delete;
        Server(Server &&aOther) noexcept = default;
        Server(int aTime, const std::vector<std::string> &aTeams);

        virtual ~Server() noexcept = default;

        Server &operator=(const Server &) = delete;
        Server &operator=(Server &&aOther) noexcept = default;

        bool Run();
};
