#pragma once

#include <memory>
#include <tbaricault/sockets.hpp>
#include <queue>
#include <string>

#include "../game/Game.hpp"
#include "../game/Trantorian.hpp"
#include "../protocol/commands/BaseCommand.hpp"
#include "../protocol/events/Event.hpp"


class Client
    : public tbaricault::sockets::tcp::Client
{
    private :
        std::string mBuffer;
        std::queue<std::unique_ptr<BaseCommand>> mCommands;
        std::string mTeam;
        Trantorian mTrantorian;

    public :
        enum class Type
        {
            Ai,
            Graphic,
            Unknown,
        };

        Type mType = Type::Unknown;

        using tbaricault::sockets::tcp::Client::Client;

        Client() noexcept = default;
        Client(const Client &) = delete;
        Client(Client &&aOther) noexcept = default;

        virtual ~Client() noexcept = default;

        Client &operator=(const Client &) = delete;
        Client &operator=(Client &&aOther) noexcept = default;

        bool Parse(std::string &aMessage, std::string &aResult);
        void PushCommand(std::unique_ptr<BaseCommand> aCommand);
        void Run(std::queue<std::unique_ptr<Event>> &aEvents, Game &aGame, int aTime);
        void InitAi(Game &aGame, std::string aTeam);
        void InitGraphic(Game &aGame);
};
