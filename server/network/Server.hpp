#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "../config/Options.hpp"


class Server final
{
    private :
        struct Client final
        {
            int mFd;
            std::string mInput;
            std::string mOutput;
            std::size_t mOutputOffset = 0;
            std::string mTeam;
            bool mHasTeam = false;
            bool mCloseAfterWrite = false;
            bool mClosing = false;
        };

        ServerOptions mOptions;
        int mListenFd = -1;
        std::vector<Client> mClients;

        void SetupSocket();
        void AcceptConnections();
        void ReadClient(Client &aClient);
        void ProcessInput(Client &aClient);
        void FlushClient(Client &aClient);
        void QueueOutput(Client &aClient, const std::string &aMessage);
        void RemoveClosedClients() noexcept;
        int AvailableSlots(const std::string &aTeam) const noexcept;


    public :
        explicit Server(ServerOptions aOptions);
        Server(Server &&) = delete;
        ~Server() noexcept;


        Server &operator=(Server &&) = delete;

        void Run();
};
