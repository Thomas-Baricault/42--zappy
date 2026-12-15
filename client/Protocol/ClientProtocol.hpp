#pragma once

#include <chrono>
#include <cstddef>
#include <deque>
#include <string>

#include "../Network/TcpConnection.hpp"
#include "LineReader.hpp"
#include "ProtocolMessage.hpp"


class ClientProtocol
{
	private :
        struct PendingCommand
        {
            std::string mCommand;
            bool mAwaitingIncantationResult = false;
        };

        static ProtocolMessage::Type ClassifyEvent(const std::string &aLine);
        static bool IsIncantationResult(const std::string &aLine);

        TcpConnection &mConnection;
        LineReader &mLineReader;
        std::deque<PendingCommand> mPendingCommands;

    public :
        static constexpr std::size_t MaxPendingCommands = 10;

        ClientProtocol(TcpConnection &aConnection, LineReader &aLineReader);

        bool CanSendCommand() const noexcept;
        std::size_t GetPendingCommandCount() const noexcept;
        std::chrono::milliseconds GetPendingCommandTimeout() const;

        void SendCommand(const std::string &aCommand);
        ProtocolMessage ReceiveMessage(std::chrono::milliseconds aTimeout);
};
