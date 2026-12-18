#include "ClientProtocol.hpp"

#include <stdexcept>
#include <string>
#include <utility>


ClientProtocol::ClientProtocol(TcpConnection &aConnection, LineReader &aLineReader) : mConnection(aConnection), mLineReader(aLineReader)
{
    return;
}

bool ClientProtocol::CanSendCommand() const noexcept
{
    return mPendingCommands.size() < MaxPendingCommands;
}

std::size_t ClientProtocol::GetPendingCommandCount() const noexcept
{
    return mPendingCommands.size();
}

std::chrono::milliseconds ClientProtocol::GetPendingCommandTimeout() const
{
    if (mPendingCommands.empty())
        throw std::logic_error("There is no pending command to receive a response for.");

    const PendingCommand &vPendingCommand = mPendingCommands.front();
    if (vPendingCommand.mCommand == "incantation")
        return std::chrono::minutes(6);
    if (vPendingCommand.mCommand == "fork")
        return std::chrono::minutes(1);

    return std::chrono::seconds(30);
}

void ClientProtocol::SendCommand(const std::string &aCommand)
{
    if (aCommand.empty() || aCommand.find_first_of("\r\n") != std::string::npos)
        throw std::invalid_argument("A protocol command must be a non-empty single line.");
    if (!CanSendCommand())
        throw std::logic_error("The maximum of 10 unanswered commands has been reached.");

    mConnection.Send(aCommand + "\n");
    mPendingCommands.push_back({aCommand, false});
}

ProtocolMessage ClientProtocol::ReceiveMessage(std::chrono::milliseconds aTimeout)
{
    const std::string vLine = mLineReader.ReadLine(aTimeout);
    const ProtocolMessage::Type vEventType = ClassifyEvent(vLine);
    if (vEventType != ProtocolMessage::Type::Response)
        return {vEventType, vLine, ""};

    const bool vAwaitingOwnIncantationResult =
        !mPendingCommands.empty() &&
        mPendingCommands.front().mCommand == "incantation" &&
        mPendingCommands.front().mAwaitingIncantationResult;
    const bool vAwaitingOwnIncantationStart =
        !mPendingCommands.empty() &&
        mPendingCommands.front().mCommand == "incantation" &&
        !mPendingCommands.front().mAwaitingIncantationResult;
    if ((IsIncantationResult(vLine) && !vAwaitingOwnIncantationResult) ||
        (vLine == "elevation en cours" && !vAwaitingOwnIncantationStart))
        return {ProtocolMessage::Type::Elevation, vLine, ""};

    if (mPendingCommands.empty())
        throw std::runtime_error("Received a server response without a pending command.");

    PendingCommand &vPendingCommand = mPendingCommands.front();
    if (vPendingCommand.mCommand == "incantation" && vLine == "elevation en cours")
    {
        vPendingCommand.mAwaitingIncantationResult = true;
        return {ProtocolMessage::Type::Response, vLine, vPendingCommand.mCommand};
    }

    if (vPendingCommand.mCommand == "incantation" && vPendingCommand.mAwaitingIncantationResult && !IsIncantationResult(vLine) && vLine != "ko")
        throw std::runtime_error("Unexpected response while waiting for the incantation result.");

    const std::string vCommand = std::move(vPendingCommand.mCommand);
    mPendingCommands.pop_front();
    return {ProtocolMessage::Type::Response, vLine, vCommand};
}

ProtocolMessage::Type ClientProtocol::ClassifyEvent(const std::string &aLine)
{
    if (aLine == "mort")
        return ProtocolMessage::Type::Death;
    if (aLine.starts_with("message "))
        return ProtocolMessage::Type::Broadcast;
    if (aLine.starts_with("deplacement "))
        return ProtocolMessage::Type::Movement;
    return ProtocolMessage::Type::Response;
}

bool ClientProtocol::IsIncantationResult(const std::string &aLine)
{
    return aLine.starts_with("niveau actuel :");
}
