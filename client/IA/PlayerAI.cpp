#include "PlayerAI.hpp"

#include <array>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>


static constexpr std::array<std::array<int, static_cast<std::size_t>(Resource::Count)>, 7> ElevationRequirements{{
    {0, 1, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 0, 0, 0},
    {0, 2, 0, 1, 0, 2, 0},
    {0, 1, 1, 2, 0, 1, 0},
    {0, 1, 2, 1, 3, 0, 0},
    {0, 1, 2, 3, 0, 1, 0},
    {0, 2, 2, 2, 2, 2, 1},
}};


PlayerAI::PlayerAI(ClientProtocol &aProtocol) : mProtocol(aProtocol), mLevel(1), mStepsSinceTurn(0), mAlive(true)
{
    return;
}


void PlayerAI::Run()
{
    mProtocol.SendCommand("inventaire");
    mProtocol.SendCommand("voir");
    mProtocol.SendCommand("connect_nbr");

    while (mAlive)
    {
        if (mProtocol.GetPendingCommandCount() > 0)
        {
            const ProtocolMessage vMessage = mProtocol.ReceiveMessage(mProtocol.GetPendingCommandTimeout());
            mAlive = ProcessMessage(vMessage);
            continue;
        }

        ChooseAction();
    }

    return;
}

static int ParseIncantationLevel(const std::string &aLine)
{
    constexpr const char *vPrefix = "niveau actuel :";
    if (!aLine.starts_with(vPrefix))
        throw std::runtime_error("Invalid incantation result from server");

    std::istringstream vStream(aLine.substr(std::char_traits<char>::length(vPrefix)));
    int vLevel = 0;
    std::string vExtra;
    if (!(vStream >> vLevel) || (vStream >> vExtra) || vLevel < 2 || vLevel > 8)
        throw std::runtime_error("Invalid player level in incantation result");

    return vLevel;
}

bool PlayerAI::ProcessMessage(const ProtocolMessage &aMessage)
{
    if (aMessage.mType == ProtocolMessage::Type::Death)
    {
        std::cout << "Player died" << std::endl;
        return false;
    }

    if (aMessage.mType == ProtocolMessage::Type::Broadcast)
    {
        std::cout << "Broadcast : " << aMessage.mLine << std::endl;
        return true;
    }

    if (aMessage.mType == ProtocolMessage::Type::Movement)
    {
        std::cout << "Movement : " << aMessage.mLine << std::endl;
        mPlayerState.mVision.clear();
        return true;
    }

    std::cout << aMessage.mCommand << " : " << aMessage.mLine << std::endl;
    if (aMessage.mCommand == "connect_nbr")
        mPlayerState.mAvailableConnections = PlayerState::ParseAvailableConnections(aMessage.mLine);
    else if (aMessage.mCommand == "inventaire")
        mPlayerState.mInventory = PlayerState::ParseInventory(aMessage.mLine);
    else if (aMessage.mCommand == "voir")
        mPlayerState.mVision = PlayerState::ParseVision(aMessage.mLine);
    else if (aMessage.mCommand == "pose linemate" && aMessage.mLine == "ok")
    {
        int &vLinemate = mPlayerState.mInventory[static_cast<std::size_t>(Resource::Linemate)];
        if (vLinemate == 0)
            throw std::runtime_error("Server confirmed placing a linemate that is not in the local inventory");
        --vLinemate;
    }
    else if (aMessage.mCommand == "incantation")
    {
        if (aMessage.mLine == "ko")
            mPlayerState.mVision.clear();
        else if (aMessage.mLine.starts_with("niveau actuel :"))
        {
            mLevel = ParseIncantationLevel(aMessage.mLine);
            mPlayerState.mVision.clear();
            std::cout << "Reached level " << mLevel << std::endl;
        }
        else if (aMessage.mLine != "elevation en cours")
            throw std::runtime_error("Unexpected incantation response from server");
    }

    return true;
}

void PlayerAI::ChooseAction()
{
    if (mPlayerState.mVision.empty())
    {
        mProtocol.SendCommand("voir");
        return;
    }

    const TileContents &vCurrentTile = mPlayerState.mVision.front();
    const std::size_t vFoodIndex = static_cast<std::size_t>(Resource::Food);
    const std::size_t vLinemateIndex = static_cast<std::size_t>(Resource::Linemate);
    if (vCurrentTile.mResources[vFoodIndex] > 0)
    {
        mProtocol.SendCommand("prend nourriture");
        mProtocol.SendCommand("voir");
        return;
    }

    if (mLevel == 1 && vCurrentTile.mResources[vLinemateIndex] > 0)
    {
        mProtocol.SendCommand("incantation");
        return;
    }

    if (mLevel == 1 && mPlayerState.mInventory[vLinemateIndex] > 0)
    {
        mProtocol.SendCommand("pose linemate");
        mProtocol.SendCommand("voir");
        return;
    }

    if (mLevel >= 2 && mLevel <= 7)
    {
        const auto &vRequirements = ElevationRequirements[static_cast<std::size_t>(mLevel - 1)];
        for (std::size_t vResource = static_cast<std::size_t>(Resource::Linemate); vResource < vRequirements.size(); ++vResource)
        {
            if (mPlayerState.mInventory[vResource] >= vRequirements[vResource] || vCurrentTile.mResources[vResource] == 0)
                continue;

            const std::string vCommand = "prend " + std::string(PlayerState::GetResourceName(static_cast<Resource>(vResource)));
            mProtocol.SendCommand(vCommand);
            mProtocol.SendCommand("inventaire");
            mProtocol.SendCommand("voir");
            return;
        }
    }

    if (mStepsSinceTurn >= 5)
    {
        mProtocol.SendCommand("droite");
        mStepsSinceTurn = 0;
    }
    else
    {
        mProtocol.SendCommand("avance");
        ++mStepsSinceTurn;
    }
    mProtocol.SendCommand("voir");
    return;
}
