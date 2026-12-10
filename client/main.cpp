#include <chrono>
#include <exception>
#include <iostream>
#include <stdexcept>

#include "../common/Colors.hpp"
#include "Parameters/ArgumentsParser.hpp"
#include "Network/TcpConnection.hpp"
#include "Protocol/ClientProtocol.hpp"
#include "Protocol/LineReader.hpp"
#include "Protocol/PlayerState.hpp"
#include "Protocol/ServerHandshake.hpp"


int main(int aArgc, char **aArgv)
{
    try
    {
        const Parameters vParameters = ArgumentsParser::ParseArguments(aArgc, aArgv);
        tbaricault::sockets::Runtime vSocketsRuntime;
        if (!vSocketsRuntime)
            throw std::runtime_error("Failed to initialize the sockets runtime.");

        TcpConnection vTcpConnection(vParameters.mHostname, vParameters.mPort);
        LineReader vLineReader(vTcpConnection);
        const ServerInfo vServerInfo = ServerHandshake::Perform(vTcpConnection, vLineReader, vParameters.mTeamName);

        std::cout << "Connected to " << vParameters.mHostname << ":" << vParameters.mPort << '\n'
                  << "Available connections : " << vServerInfo.mAvailableConnections << '\n'
                  << "World size : " << vServerInfo.mWidth << "x" << vServerInfo.mHeight << std::endl;

        ClientProtocol vProtocol(vTcpConnection, vLineReader);
        PlayerState vPlayerState;
        vProtocol.SendCommand("inventaire");
        vProtocol.SendCommand("voir");
        vProtocol.SendCommand("connect_nbr");

        while (vProtocol.GetPendingCommandCount() > 0)
        {
            const ProtocolMessage vMessage = vProtocol.ReceiveMessage(std::chrono::seconds(30));
            if (vMessage.mType == ProtocolMessage::Type::Death)
            {
                std::cout << "Player died." << std::endl;
                break;
            }
            if (vMessage.mType == ProtocolMessage::Type::Response)
            {
                std::cout << vMessage.mCommand << " : " << vMessage.mLine << std::endl;
                if (vMessage.mCommand == "connect_nbr")
                    vPlayerState.mAvailableConnections = PlayerState::ParseAvailableConnections(vMessage.mLine);
                else if (vMessage.mCommand == "inventaire")
                    vPlayerState.mInventory = PlayerState::ParseInventory(vMessage.mLine);
                else if (vMessage.mCommand == "voir")
                    vPlayerState.mVision = PlayerState::ParseVision(vMessage.mLine);
            }
        }

        std::cout << "Available connections : " << vPlayerState.mAvailableConnections << '\n'
                  << "Food in inventory : "
                  << vPlayerState.mInventory[static_cast<std::size_t>(Resource::Food)] << '\n'
                  << "Visible tiles : " << vPlayerState.mVision.size() << std::endl;
    }
    catch (const std::exception &aError)
    {
        std::cerr << Deny << Red << " " << aError.what() << Reset_Color << std::endl;
        return 1;
    }

    return 0;
}
