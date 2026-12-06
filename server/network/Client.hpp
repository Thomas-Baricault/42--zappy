#pragma once

#include <memory>
#include <tbaricault/cli.hpp>
#include <tbaricault/sockets.hpp>
#include <queue>
#include <string>

#include "../game/Game.hpp"
#include "../game/Trantorian.hpp"
#include "../protocol/Command.hpp"


class Server;


class Client final
    : public tbaricault::sockets::tcp::Client
{
    private :
        std::string mBuffer;
        std::queue<Command> mCommands;
        std::shared_ptr<Trantorian> mTrantorian;

    public :
        enum class Type
        {
            Ai,
            Graphic,
            Unknown,
        };

        Type mType = Type::Unknown;

        using tbaricault::sockets::tcp::Client::Client;

        static tbaricault::cli::Command &AiCli();
        static tbaricault::cli::Command &GraphicCli();

        Client() noexcept = default;
        Client(const Client &) = delete;
        Client(Client &&aOther) noexcept = default;

        virtual ~Client() noexcept = default;

        Client &operator=(const Client &) = delete;
        Client &operator=(Client &&aOther) noexcept = default;

        void Parse(Server &aServer, std::string &aMessage);
        void Run(Server &aServer, int aTime);

        void PushCommand(const tbaricault::cli::Command &aCommand);
        std::string Execute(Server &aServer, const Command &aCommand);
};
