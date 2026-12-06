#pragma once

#include <queue>
#include <string>
#include <tbaricault/math.hpp>
#include <tbaricault/sockets.hpp>
#include <vector>

#include "Client.hpp"
#include "../game/Game.hpp"


class Server final
    : public tbaricault::sockets::tcp::Server<Client>
{
    private :
        int mTime;
        Game mGame;
        std::queue<std::string> mEvents;
        int mId = 0;

    protected :
        virtual void _handleConnect(Client &aClient) override;
        virtual void _handleDisconnect(Client &aClient) override;
        virtual void _handleMessage(Client &aClient, std::string &aMessage) override;

    public :
        Server() noexcept = default;
        Server(const Server &) = delete;
        Server(Server &&aOther) noexcept = default;
        Server(int aTime, const std::vector<std::string> &aTeams, const tbaricault::math::Vector2<int> &aSize);

        virtual ~Server() noexcept = default;

        Server &operator=(const Server &) = delete;
        Server &operator=(Server &&aOther) noexcept = default;

        Game &GetGame() noexcept;

        int GenId() noexcept;

        void PushEvent(std::string aEvent);

        bool Run();
};
