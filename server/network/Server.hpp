#pragma once

#include <atomic>
#include <memory>
#include <queue>
#include <string>
#include <tbaricault/sockets.hpp>

#include "../protocol/Command.hpp"
#include "Client.hpp"


class Server final
    : public tbaricault::sockets::tcp::Server<Client>
{
    private :
        static std::unique_ptr<Server> mInstance;
        static std::atomic<bool> mRunning;

        int mTime;
        int mTicksUntilReplenish = 126;
        std::queue<std::string> mEvents;

    protected :
        virtual void _handleConnect(Client &aClient) override;
        virtual void _handleDisconnect(Client &aClient) override;
        virtual void _handleMessage(Client &aClient, std::string &aMessage) override;

    public :
        static Server &New(int aTime);
        static Server &Instance();
        static void Interrupt();

        static int Sgt(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand);
        static int Sst(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand);

        Server() noexcept = delete;
        Server(const Server &) = delete;
        Server(Server &&aOther) noexcept = default;
        Server(int aTime);

        virtual ~Server() noexcept = default;

        Server &operator=(const Server &) = delete;
        Server &operator=(Server &&) noexcept = delete;

        void PushEvent(const std::string &aEvent);

        bool Run();

        Command Sgt() const;
};
