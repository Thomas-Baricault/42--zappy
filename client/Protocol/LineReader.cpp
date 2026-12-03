#include "LineReader.hpp"

#include <chrono>
#include <stdexcept>


LineReader::LineReader(TcpConnection &aConnection) : mConnection(aConnection)
{
    return;
}

std::string LineReader::ReadLine(std::chrono::milliseconds aTimeout)
{
    if (aTimeout.count() < 0)
        throw std::invalid_argument("Line read timeout cannot be negative.");

    const auto vDeadline = std::chrono::steady_clock::now() + aTimeout;
    std::size_t vNewlinePosition = mBuffer.find('\n');
    while (vNewlinePosition == std::string::npos)
    {
        const auto vNow = std::chrono::steady_clock::now();
        if (vNow >= vDeadline)
            throw std::runtime_error("Timed out while waiting for a complete protocol line.");

        const std::chrono::milliseconds vRemaining =
            std::chrono::ceil<std::chrono::milliseconds>(vDeadline - vNow);
        const std::string vChunk = mConnection.ReceiveFor(vRemaining);
        if (vChunk.empty())
            throw std::runtime_error("Server closed the connection before completing a protocol line.");
        mBuffer += vChunk;
        vNewlinePosition = mBuffer.find('\n');
    }

    std::string vLine = mBuffer.substr(0, vNewlinePosition);
    mBuffer.erase(0, vNewlinePosition + 1);
    if (!vLine.empty() && vLine.back() == '\r')
        vLine.pop_back();
    return vLine;
}
