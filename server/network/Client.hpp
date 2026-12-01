#pragma once

#include <tbaricault/sockets.hpp>
#include <queue>
#include <string>

#include "../game/Trantorian.hpp"
#include "../protocol/commands/AiCommand.hpp"


class Client
    : public tbaricault::sockets::tcp::Client
{
    private :
        std::string mBuffer;
        std::queue<std::unique_ptr<AiCommand>> mCommands;
        Trantorian mTrantorian;

    public :
        using tbaricault::sockets::tcp::Client::Client;

        Client() noexcept = default;
        Client(const Client &) = delete;
        Client(Client &&aOther) noexcept = default;

        virtual ~Client() noexcept = default;

        Client &operator=(const Client &) = delete;
        Client &operator=(Client &&aOther) noexcept = default;

        std::string Parse(std::string &aMessage);
        void PushCommand(std::unique_ptr<AiCommand> aCommand);
        void Run(int t);
};
