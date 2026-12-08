#pragma once

#include <queue>
#include <string>
#include <tbaricault/cli.hpp>
#include <tbaricault/sockets.hpp>

#include "../protocol/Command.hpp"


class Server;
class Trantorian;


class Client final
    : public tbaricault::sockets::tcp::Client
{
    private :
        static constexpr std::size_t mMaxBufferSize = 1024;

        std::string mBuffer;
        std::queue<Command> mCommands;
        Trantorian *mTrantorian = nullptr;

    public :
        enum class Type
        {
            Ai,
            Graphic,
            Unknown,
        };

        Type mType = Type::Unknown;
        Server *mServer = nullptr;

        using tbaricault::sockets::tcp::Client::Client;

        static tbaricault::cli::Command &AiCli();
        static tbaricault::cli::Command &GraphicCli();

        Client() noexcept = default;
        Client(const Client &) = delete;
        Client(Client &&aOther) noexcept = default;

        virtual ~Client() noexcept = default;

        Client &operator=(const Client &) = delete;
        Client &operator=(Client &&aOther) noexcept = default;

        Trantorian &GetTrantorian() const;

        void Destroy();

        void Parse(std::string &aMessage);
        void Run(int aTime);
};
