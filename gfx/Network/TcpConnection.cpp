#include "TcpConnection.hpp"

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

void TcpConnection::Close() noexcept
{
    mClient.close();
}

void TcpConnection::Send(const std::string &aData)
{
    if (!mClient.send(aData))
        throw std::runtime_error("Failed to send data to the server.");
}

std::optional<std::string> TcpConnection::ReceiveAvailable()
{
    pollfd vDescriptor{mClient._handle, POLLIN, 0};
    int vResult;
    do
    {
        vResult = poll(&vDescriptor, 1, 0);
    } while (vResult < 0 && errno == EINTR);

    if (vResult < 0)
        throw std::system_error(errno, std::generic_category(), "Failed to poll server connection");
    if (vResult == 0)
        return std::nullopt;
    if ((vDescriptor.revents & (POLLERR | POLLNVAL)) != 0)
        throw std::runtime_error("Server connection failed while waiting for data.");
    if ((vDescriptor.revents & (POLLIN | POLLHUP)) == 0)
        throw std::runtime_error("Server connection became unavailable.");

    std::string vData;
    if (!mClient.receive(vData) || vData.empty())
        throw std::runtime_error("Server closed the connection.");
    return vData;
}
