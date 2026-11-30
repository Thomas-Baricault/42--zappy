#pragma once


#include <tbaricault/sockets.hpp>

#include "Client.hpp"
#include "game/Game.hpp"


class Server
    : public tbaricault::sockets::tcp::Server<Client>
{

    public:

        using tbaricault::sockets::tcp::Server<Client>::Server;


        Server() noexcept = default;
        Server(const Server &) = delete;
        Server(Server &&aOther) noexcept = default;

        virtual ~Server() noexcept = default;

        Server &operator=(const Server &) = delete;
        Server &operator=(Server &&aOther) noexcept = default;


    protected:

        virtual void _handleConnect(Client &aClient) override;
        virtual void _handleDisconnect(Client &aClient) override;
        virtual void _handleMessage(Client &aClient, std::string &aMessage) override;


    private:

        game::Game mGame;

};
