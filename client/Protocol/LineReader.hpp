#pragma once


#include <chrono>
#include <string>

#include "../Network/TcpConnection.hpp"


class LineReader
{
    private :
        TcpConnection &mConnection;
        std::string mBuffer;

    public :
        explicit LineReader(TcpConnection &aConnection);

        std::string ReadLine(std::chrono::milliseconds aTimeout);
};
