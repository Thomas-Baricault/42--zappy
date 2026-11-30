#include <algorithm>
#include <array>
#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <iostream>
#include <netinet/in.h>
#include <poll.h>
#include <stdexcept>
#include <system_error>
#include <sys/socket.h>
#include <unistd.h>
#include <utility>

#include "../../common/Colors.hpp"
#include "Server.hpp"


static constexpr std::size_t MaxLineLength = 65536;

static void SetNonBlocking(int aFd)
{
    const int vFlags = fcntl(aFd, F_GETFL, 0);

    if (vFlags == -1 || fcntl(aFd, F_SETFL, vFlags | O_NONBLOCK) == -1)
        throw std::system_error(errno, std::generic_category(), "fcntl");
}

Server::Server(ServerOptions aOptions) : mOptions(std::move(aOptions))
{
}

Server::~Server() noexcept
{
    for (const Client &vClient : mClients)
        close(vClient.mFd);
    if (mListenFd != -1)
        close(mListenFd);
}


void Server::Run()
{
    SetupSocket();

    while (true)
    {
        std::vector<pollfd> vDescriptors;
        vDescriptors.reserve(mClients.size() + 1);
        vDescriptors.push_back({mListenFd, POLLIN, 0});
        for (const Client &vClient : mClients)
        {
            short vEvents = vClient.mCloseAfterWrite ? 0 : POLLIN;
            if (vClient.mOutputOffset < vClient.mOutput.size())
                vEvents = static_cast<short>(vEvents | POLLOUT);
            vDescriptors.push_back({vClient.mFd, vEvents, 0});
        }

        const int vReady = poll(vDescriptors.data(), vDescriptors.size(), -1);
        if (vReady == -1)
        {
            if (errno == EINTR)
                continue;
            throw std::system_error(errno, std::generic_category(), "poll");
        }

        const std::size_t vClientCount = mClients.size();
        for (std::size_t vIndex = 0; vIndex < vClientCount; ++vIndex)
        {
            Client &vClient = mClients[vIndex];
            const short vEvents = vDescriptors[vIndex + 1].revents;

            if ((vEvents & POLLIN) != 0 && !vClient.mClosing)
                ReadClient(vClient);
            if ((vEvents & POLLOUT) != 0 && !vClient.mClosing)
                FlushClient(vClient);
            if ((vEvents & (POLLERR | POLLHUP | POLLNVAL)) != 0)
                vClient.mClosing = true;
            if (vClient.mCloseAfterWrite && vClient.mOutputOffset == vClient.mOutput.size())
                vClient.mClosing = true;
        }

        RemoveClosedClients();
        if ((vDescriptors[0].revents & POLLIN) != 0)
            AcceptConnections();
    }
}

void Server::SetupSocket()
{
    mListenFd = socket(AF_INET, SOCK_STREAM, 0);
    if (mListenFd == -1)
        throw std::system_error(errno, std::generic_category(), "socket");

    const int vReuseAddress = 1;
    if (setsockopt(mListenFd, SOL_SOCKET, SO_REUSEADDR, &vReuseAddress, sizeof(vReuseAddress)) == -1)
        throw std::system_error(errno, std::generic_category(), "setsockopt");
    SetNonBlocking(mListenFd);

    sockaddr_in vAddress{};
    vAddress.sin_family = AF_INET;
    vAddress.sin_addr.s_addr = htonl(INADDR_ANY);
    vAddress.sin_port = htons(mOptions.mPort);
    if (bind(mListenFd, reinterpret_cast<sockaddr *>(&vAddress), sizeof(vAddress)) == -1)
        throw std::system_error(errno, std::generic_category(), "bind");
    if (listen(mListenFd, SOMAXCONN) == -1)
        throw std::system_error(errno, std::generic_category(), "listen");
}

void Server::AcceptConnections()
{
    while (true)
    {
        const int vFd = accept(mListenFd, nullptr, nullptr);
        if (vFd == -1)
        {
            if (errno == EINTR)
                continue;
            if (errno == EAGAIN || errno == EWOULDBLOCK)
                return;
            throw std::system_error(errno, std::generic_category(), "accept");
        }

        try
        {
            SetNonBlocking(vFd);
        }
        catch (const std::system_error &)
        {
            close(vFd);
            throw;
        }
        Client vClient{};
        vClient.mFd = vFd;
        vClient.mOutput = "BIENVENUE\n";
        mClients.push_back(std::move(vClient));
    }
}

void Server::ReadClient(Client &aClient)
{
    std::array<char, 4096> vBuffer{};
    while (true)
    {
        const ssize_t vBytesRead = recv(aClient.mFd, vBuffer.data(), vBuffer.size(), 0);
        if (vBytesRead == 0)
        {
            aClient.mClosing = true;
            return;
        }
        if (vBytesRead == -1)
        {
            if (errno == EINTR)
                continue;
            if (errno == EAGAIN || errno == EWOULDBLOCK)
                return;
            std::cerr << Red << "Client read failed: " << std::strerror(errno) << Reset_Color
                      << '\n';
            aClient.mClosing = true;
            return;
        }

        aClient.mInput.append(vBuffer.data(), static_cast<std::size_t>(vBytesRead));
        ProcessInput(aClient);
        if (aClient.mClosing || aClient.mCloseAfterWrite)
            return;
        if (aClient.mInput.size() > MaxLineLength)
        {
            QueueOutput(aClient, "ko\n");
            aClient.mCloseAfterWrite = true;
            return;
        }
    }
}

void Server::ProcessInput(Client &aClient)
{
    while (true)
    {
        const std::size_t vNewline = aClient.mInput.find('\n');
        if (vNewline == std::string::npos)
            return;
        if (vNewline > MaxLineLength)
        {
            QueueOutput(aClient, "ko\n");
            aClient.mCloseAfterWrite = true;
            return;
        }

        std::string vLine = aClient.mInput.substr(0, vNewline);
        aClient.mInput.erase(0, vNewline + 1);
        if (!vLine.empty() && vLine.back() == '\r')
            vLine.pop_back();

        if (!aClient.mHasTeam)
        {
            const auto vTeam = std::find(mOptions.mTeams.begin(), mOptions.mTeams.end(), vLine);
            const int vSlots = AvailableSlots(vLine);
            if (vTeam == mOptions.mTeams.end() || vSlots == 0)
            {
                QueueOutput(aClient, "ko\n");
                aClient.mCloseAfterWrite = true;
                return;
            }

            aClient.mTeam = vLine;
            aClient.mHasTeam = true;
            QueueOutput(aClient, std::to_string(vSlots - 1) + "\n" +
                                     std::to_string(mOptions.mWidth) + " " +
                                     std::to_string(mOptions.mHeight) + "\n");
            continue;
        }

        QueueOutput(aClient, "ko\n");
    }
}

void Server::FlushClient(Client &aClient)
{
    while (aClient.mOutputOffset < aClient.mOutput.size())
    {
        const ssize_t vBytesSent = send(aClient.mFd, aClient.mOutput.data() + aClient.mOutputOffset, aClient.mOutput.size() - aClient.mOutputOffset, MSG_NOSIGNAL);
        if (vBytesSent == -1)
        {
            if (errno == EINTR)
                continue;
            if (errno == EAGAIN || errno == EWOULDBLOCK)
                return;
            std::cerr << Red << "Client write failed: " << std::strerror(errno) << Reset_Color
                      << '\n';
            aClient.mClosing = true;
            return;
        }
        if (vBytesSent == 0)
        {
            aClient.mClosing = true;
            return;
        }
        aClient.mOutputOffset += static_cast<std::size_t>(vBytesSent);
    }
    aClient.mOutput.clear();
    aClient.mOutputOffset = 0;
}

void Server::QueueOutput(Client &aClient, const std::string &aMessage)
{
    aClient.mOutput.append(aMessage);
}

void Server::RemoveClosedClients() noexcept
{
    const auto vNewEnd = std::remove_if(mClients.begin(), mClients.end(), [](const Client &aClient)
                                        {
        if (!aClient.mClosing)
			return false;
        close(aClient.mFd);
        return true; });
    mClients.erase(vNewEnd, mClients.end());
}

int Server::AvailableSlots(const std::string &aTeam) const noexcept
{
    const auto vTeamIt = std::find(mOptions.mTeams.begin(), mOptions.mTeams.end(), aTeam);
    if (vTeamIt == mOptions.mTeams.end())
        return 0;

    const auto vConnected = std::count_if(mClients.begin(), mClients.end(), [&aTeam](const Client &aClient)
                                          { return aClient.mHasTeam && aClient.mTeam == aTeam; });
    return std::max(0, mOptions.mClientsPerTeam - static_cast<int>(vConnected));
}
