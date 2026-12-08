#include "TcpConnection.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

#include <cerrno>
#include <poll.h>


TcpConnection::TcpConnection(const std::string &aHostname, std::uint16_t aPort)
{
    const std::string vService = std::to_string(aPort);
    const tbaricault::sockets::SocketInfos vSocketInfos{
        tbaricault::sockets::AddressFamily::Auto,
        tbaricault::sockets::SocketType::Stream,
        tbaricault::sockets::Protocol::TCP,
    };
    const std::vector<tbaricault::sockets::Address> vAddresses =
        tbaricault::sockets::Address::describeHost(aHostname, vService, vSocketInfos);

    if (vAddresses.empty())
        throw std::runtime_error("Could not resolve server address '" + aHostname + "'.");

    for (const tbaricault::sockets::Address &vAddress : vAddresses)
    {
        tbaricault::sockets::tcp::Client vCandidate(vAddress.getFamily());
        if (vCandidate.connect(vAddress))
        {
            mClient = std::move(vCandidate);
            return;
        }
    }

    throw std::runtime_error("Could not connect to server at " + aHostname + ":" + vService + ".");
}

void TcpConnection::Send(const std::string &aData)
{
    if (!mClient.send(aData))
        throw std::runtime_error("Failed to send data to the server.");
}

void TcpConnection::Close() noexcept
{
    mClient.close();
}

std::string TcpConnection::Receive()
{
    std::string vData;
    if (!mClient.receive(vData))
        throw std::runtime_error("Failed to receive data from the server.");
    return vData;
}

std::string TcpConnection::ReceiveFor(std::chrono::milliseconds aTimeout)
{
    if (aTimeout.count() < 0)
        throw std::invalid_argument("Receive timeout cannot be negative.");

    pollfd vDescriptor{mClient._handle, POLLIN, 0};
    const auto vMaxTimeout = static_cast<std::chrono::milliseconds::rep>(std::numeric_limits<int>::max());
    const int vPollTimeout = static_cast<int>(std::min(aTimeout.count(), vMaxTimeout));
    const int vResult = poll(&vDescriptor, 1, vPollTimeout);

    if (vResult == 0)
        throw std::runtime_error("Timed out while waiting for data from the server.");
    if (vResult < 0)
        throw std::system_error(errno, std::generic_category(), "Failed to wait for server data");
    if ((vDescriptor.revents & (POLLERR | POLLNVAL)) != 0)
        throw std::runtime_error("Server connection failed while waiting for data.");
    if ((vDescriptor.revents & (POLLIN | POLLHUP)) == 0)
        throw std::runtime_error("Server connection became unavailable.");

    return Receive();
}
