#pragma once

#include <cstdint>
#include <optional>
#include <string>

#include <tbaricault/sockets.hpp>


class TcpConnection
{
    private :
        tbaricault::sockets::tcp::Client mClient;

    public :
        TcpConnection(const std::string &aHostname, std::uint16_t aPort);
        ~TcpConnection() noexcept = default;

        void Close() noexcept;
        void Send(const std::string &aData);
        std::optional<std::string> ReceiveAvailable();
};
