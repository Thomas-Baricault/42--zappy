#include "PlayerAI.hpp"

#include <array>
#include <charconv>
#include <cstdlib>
#include <iostream>
#include <random>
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

static constexpr std::array<int, 7> ElevationPlayers{1, 2, 2, 4, 4, 6, 6};
static constexpr int SurvivalEnterThreshold = 4 * 126;
static constexpr int SurvivalExitThreshold = 6 * 126;

static std::string CreateClientId()
{
    static std::random_device vRandom;
    return std::to_string(vRandom()) + std::to_string(vRandom());
}


PlayerAI::PlayerAI(ClientProtocol &aProtocol, const std::string &aTeamName) : mProtocol(aProtocol), mTeamName(aTeamName), mClientId(CreateClientId()), mLevel(1), mStepsSinceTurn(0), mAnnouncedLevel(0), mLevelStatusObservation(0), mGatherWaitScans(0), mTeamStatusObservation(0), mLifeStatusObservation(0), mRendezvousDirection(-1), mRendezvousWaitScans(0), mObservationCount(0), mRitualFailureObservation(0), mAlive(true), mRitualFailed(false), mTurnLeftNext(false), mAnnouncedResourceReady(false), mRendezvousLeader(false), mTeamStatusNeedsRefresh(false), mLifeStatusNeedsRefresh(false), mTeamStatusSupported(true), mSurvivalStatusSupported(true), mSurvivalMode(false)
{
    return;
}

void PlayerAI::Run()
{
    mProtocol.SendCommand("inventaire");
    mProtocol.SendCommand("voir");
    mProtocol.SendCommand("connect_nbr");
    mProtocol.SendCommand("team_status");
    mProtocol.SendCommand("survival_status");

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
        mAudio.PlaySfx("death");
        std::cout << "Player died" << std::endl;
        return false;
    }

    if (aMessage.mType == ProtocolMessage::Type::Broadcast)
    {
        mAudio.PlaySfx("broadcast");
        std::cout << "Broadcast : " << aMessage.mLine << std::endl;
        ProcessBroadcast(aMessage.mLine);
        return true;
    }

    if (aMessage.mType == ProtocolMessage::Type::Elevation)
    {
        std::cout << "Elevation : " << aMessage.mLine << std::endl;
        HandleElevation(aMessage.mLine);
        return true;
    }

    if (aMessage.mType == ProtocolMessage::Type::Movement)
    {
        std::cout << "Movement : " << aMessage.mLine << std::endl;
        mPlayerState.mVision.clear();
        mPlannedActions.clear();
        mSameTileLevelPeerIds.clear();
        mRendezvousPeerId.clear();
        mRendezvousDirection = -1;
        mRendezvousWaitScans = 0;
        mRendezvousLeader = false;
        mStepsSinceTurn = 0;
        mGatherWaitScans = 0;
        mRitualFailed = false;
        return true;
    }

    std::cout << aMessage.mCommand << " : " << aMessage.mLine << std::endl;
    if (aMessage.mCommand == "connect_nbr")
        mPlayerState.mAvailableConnections = PlayerState::ParseAvailableConnections(aMessage.mLine);
    else if (aMessage.mCommand == "team_status")
    {
        if (aMessage.mLine == "ko")
        {
            mTeamStatusSupported = false;
            mTeamStatusNeedsRefresh = false;
        }
        else
        {
            mPlayerState.mTeamPopulation = PlayerState::ParseTeamPopulation(aMessage.mLine);
            mPlayerState.mAvailableConnections = mPlayerState.mTeamPopulation.mFreeConnections;
            mTeamStatusObservation = mObservationCount;
            mTeamStatusNeedsRefresh = false;
        }
    }
    else if (aMessage.mCommand == "survival_status")
    {
        if (aMessage.mLine == "ko")
        {
            mSurvivalStatusSupported = false;
            mLifeStatusNeedsRefresh = false;
        }
        else
        {
            mPlayerState.mLifeUnits = PlayerState::ParseLifeUnits(aMessage.mLine);
            mLifeStatusObservation = mObservationCount;
            mLifeStatusNeedsRefresh = false;
        }
    }
    else if (aMessage.mCommand == "inventaire")
    {
        mPlayerState.mInventory = PlayerState::ParseInventory(aMessage.mLine);
        if (!mSurvivalStatusSupported)
            mPlayerState.mLifeUnits = mPlayerState.mInventory[static_cast<std::size_t>(Resource::Food)];
    }
    else if (aMessage.mCommand == "voir")
    {
        mPlayerState.mVision = PlayerState::ParseVision(aMessage.mLine);
        ++mObservationCount;
        if (mRitualFailed && mObservationCount - mRitualFailureObservation >= 16)
            mRitualFailed = false;
        for (auto vPeer = mTeamLevelPeerIds.begin(); vPeer != mTeamLevelPeerIds.end();)
        {
            if (mObservationCount - vPeer->second > 8)
            {
                mSameTileLevelPeerIds.erase(vPeer->first);
                vPeer = mTeamLevelPeerIds.erase(vPeer);
                mRitualFailed = false;
            }
            else
                ++vPeer;
        }
        for (auto vPeer = mSameTileLevelPeerIds.begin(); vPeer != mSameTileLevelPeerIds.end();)
            if (mObservationCount - vPeer->second > 8)
                vPeer = mSameTileLevelPeerIds.erase(vPeer);
            else
                ++vPeer;
    }
    else if (aMessage.mCommand == "pose linemate" && aMessage.mLine == "ok")
    {
        int &vLinemate = mPlayerState.mInventory[static_cast<std::size_t>(Resource::Linemate)];
        if (vLinemate == 0)
            throw std::runtime_error("Server confirmed placing a linemate that is not in the local inventory");
        --vLinemate;
    }
    else if (aMessage.mCommand.starts_with("pose ") && aMessage.mLine == "ok")
    {
        for (std::size_t vResource = static_cast<std::size_t>(Resource::Deraumere); vResource < mPlayerState.mInventory.size(); ++vResource)
        {
            if (aMessage.mCommand != "pose " + std::string(PlayerState::GetResourceName(static_cast<Resource>(vResource))))
                continue;
            int &vCount = mPlayerState.mInventory[vResource];
            if (vCount == 0)
                throw std::runtime_error("Server confirmed placing a resource that is not in the local inventory");
            --vCount;
            break;
        }
    }
    else if (aMessage.mCommand == "prend nourriture" && aMessage.mLine == "ok")
    {
        mAudio.PlaySfx("pickup");
        mLifeStatusNeedsRefresh = true;
    }
    else if (aMessage.mCommand.starts_with("prend ") && aMessage.mLine == "ok")
        mAudio.PlaySfx("pickup");
    else if (aMessage.mCommand == "avance" && aMessage.mLine == "ok")
    {
        mRitualFailed = false;
        mSameTileLevelPeerIds.clear();
        mGatherWaitScans = 0;
        mRendezvousDirection = -1;
    }
    else if ((aMessage.mCommand == "gauche" || aMessage.mCommand == "droite") && aMessage.mLine == "ok")
        mRendezvousDirection = -1;
    else if (aMessage.mCommand == "fork")
    {
        if (aMessage.mLine != "ok" && aMessage.mLine != "ko")
            throw std::runtime_error("Unexpected fork response from server");
        mTeamStatusNeedsRefresh = true;
        mLifeStatusNeedsRefresh = true;
    }
    else if (aMessage.mCommand == "incantation")
    {
        if (aMessage.mLine != "elevation en cours")
            mLifeStatusNeedsRefresh = true;

        if (aMessage.mLine == "ko")
        {
            mRitualFailed = true;
            mRitualFailureObservation = mObservationCount;
            mPlayerState.mVision.clear();
        }
        else if (aMessage.mLine.starts_with("niveau actuel :"))
            HandleElevation(aMessage.mLine);
        else if (aMessage.mLine == "elevation en cours")
            mAudio.PlaySfx("incantationStart");
        else
            throw std::runtime_error("Unexpected incantation response from server");
    }

    return true;
}

void PlayerAI::HandleElevation(const std::string &aLine)
{
    if (aLine == "elevation en cours")
    {
        mAudio.PlaySfx("incantationStart");
        return;
    }
    mAudio.PlaySfx("incantationSuccess");
    mLevel = ParseIncantationLevel(aLine);
    mPlayerState.mVision.clear();
    mPlannedActions.clear();
    mTeamLevelPeerIds.clear();
    mSameTileLevelPeerIds.clear();
    mRendezvousPeerId.clear();
    mRendezvousDirection = -1;
    mRitualFailed = false;
    mAnnouncedLevel = 0;
    mLevelStatusObservation = 0;
    mAnnouncedResourceReady = false;
    mGatherWaitScans = 0;
    mRendezvousWaitScans = 0;
    mRendezvousLeader = false;
    std::cout << "Reached level " << mLevel << std::endl;
    return;
}

void PlayerAI::ChooseAction()
{
    if (mPlayerState.mVision.empty())
    {
        mProtocol.SendCommand("voir");
        return;
    }

    const TileContents &vCurrentTile = mPlayerState.mVision.front();
    const bool vSurvivalPriority = mSurvivalMode
        ? (mPlayerState.mLifeUnits < SurvivalExitThreshold)
        : (mPlayerState.mLifeUnits <= SurvivalEnterThreshold);
    if (vSurvivalPriority != mSurvivalMode)
    {
        mSurvivalMode = vSurvivalPriority;
        if (mSurvivalMode)
        {
            mPlannedActions.clear();
            mSameTileLevelPeerIds.clear();
            mRendezvousPeerId.clear();
            mRendezvousDirection = -1;
            mRendezvousWaitScans = 0;
            mRendezvousLeader = false;
        }
    }

    const std::size_t vFoodIndex = static_cast<std::size_t>(Resource::Food);
    if (vCurrentTile.mResources[vFoodIndex] > 0)
    {
        mPlannedActions.clear();
        mProtocol.SendCommand("prend nourriture");
        mProtocol.SendCommand("voir");
        return;
    }

    if (mSurvivalStatusSupported && (mLifeStatusNeedsRefresh || mObservationCount - mLifeStatusObservation >= 4))
    {
        mProtocol.SendCommand("survival_status");
        return;
    }

    static constexpr std::array<int, static_cast<std::size_t>(Resource::Count)> NoRequirements{};
    const auto &vRequirements = mLevel <= 7 ? ElevationRequirements[static_cast<std::size_t>(mLevel - 1)] : NoRequirements;
    const int vRequiredPlayers = mLevel <= 7 ? ElevationPlayers[static_cast<std::size_t>(mLevel - 1)] : 0;
    const bool vPlayersPresent = mLevel < 8 && vCurrentTile.mPlayers + 1 >= vRequiredPlayers;
    const bool vMinPeersPresent = mLevel == 1 || mLevel >= 8 ||
        mSameTileLevelPeerIds.size() >= static_cast<std::size_t>(vRequiredPlayers - 1);
    const bool vAllPeersPresent = mLevel == 1 || mLevel >= 8 ||
        mSameTileLevelPeerIds.size() >= mTeamLevelPeerIds.size();
    const bool vPeersGathered = vMinPeersPresent && (vAllPeersPresent || mGatherWaitScans >= 1);
    const bool vGroupPresent = vPlayersPresent && vPeersGathered;
    if (vGroupPresent)
        mGatherWaitScans = 0;
    if (vGroupPresent && !vSurvivalPriority)
    {
        for (std::size_t vResource = static_cast<std::size_t>(Resource::Linemate); vResource < vRequirements.size(); ++vResource)
        {
            if (vCurrentTile.mResources[vResource] >= vRequirements[vResource] || mPlayerState.mInventory[vResource] == 0)
                continue;

            const std::string vCommand = "pose " + std::string(PlayerState::GetResourceName(static_cast<Resource>(vResource)));
            mProtocol.SendCommand(vCommand);
            mProtocol.SendCommand("voir");
            return;
        }

        bool vHasRitualResources = true;
        for (std::size_t vResource = static_cast<std::size_t>(Resource::Linemate); vResource < vRequirements.size(); ++vResource)
            if (vCurrentTile.mResources[vResource] < vRequirements[vResource])
                vHasRitualResources = false;
        if (vHasRitualResources && !mRitualFailed && (mRendezvousPeerId.empty() || mClientId < mRendezvousPeerId))
        {
            mProtocol.SendCommand("incantation");
            return;
        }
        if (!mRendezvousPeerId.empty() && mClientId > mRendezvousPeerId)
        {
            if (mObservationCount - mLevelStatusObservation >= 2)
                AnnounceLevelStatus(false);
            else
                mProtocol.SendCommand("voir");
            return;
        }
    }

    const bool vHasActiveRendezvous = !vSurvivalPriority && !mRendezvousPeerId.empty() && !mRendezvousLeader;
    const bool vCanBecomeLeader = HasRequiredInventory(vRequirements);
    static constexpr std::array<int, static_cast<std::size_t>(Resource::Count)> MaxRitualInventory{{0, 2, 2, 3, 3, 2, 1}};
    if (!vGroupPresent && !vSurvivalPriority && !(vHasActiveRendezvous && mRendezvousDirection == 0))
    {
        for (std::size_t vResource = static_cast<std::size_t>(Resource::Linemate); vResource < vRequirements.size(); ++vResource)
        {
            const int vTargetCount = (vHasActiveRendezvous || vCanBecomeLeader) ? vRequirements[vResource] : std::max(vRequirements[vResource], MaxRitualInventory[vResource]);
            if (mPlayerState.mInventory[vResource] >= vTargetCount || vCurrentTile.mResources[vResource] == 0)
                continue;

            mPlannedActions.clear();
            const std::string vCommand = "prend " + std::string(PlayerState::GetResourceName(static_cast<Resource>(vResource)));
            mProtocol.SendCommand(vCommand);
            mProtocol.SendCommand("inventaire");
            mProtocol.SendCommand("voir");
            return;
        }
    }

    const bool vIsLeader = mRendezvousLeader || (vCanBecomeLeader && mRendezvousPeerId.empty());
    if (!vSurvivalPriority && mLevel > 1 && mLevel < 8 && vIsLeader && !vGroupPresent)
    {
        if (mObservationCount - mLevelStatusObservation >= 2)
        {
            AnnounceLevelStatus(true);
            return;
        }
        if (vMinPeersPresent)
            ++mGatherWaitScans;
        mProtocol.SendCommand("voir");
        return;
    }

    const bool vCanLead = (vCanBecomeLeader && mRendezvousPeerId.empty()) || mRendezvousLeader;
    if (!vSurvivalPriority && mLevel < 8 && mLevel > 1 &&
        (mAnnouncedLevel != mLevel || mAnnouncedResourceReady != vCanLead || mObservationCount - mLevelStatusObservation >= 2))
    {
        AnnounceLevelStatus(vCanLead);
        return;
    }

    if (!vSurvivalPriority && vPlayersPresent && mLevel > 1 && !vPeersGathered && mGatherWaitScans < 5)
    {
        ++mGatherWaitScans;
        mProtocol.SendCommand("voir");
        return;
    }

    if (!mPlannedActions.empty())
    {
        const std::string vAction = std::move(mPlannedActions.front());
        mPlannedActions.pop_front();
        mProtocol.SendCommand(vAction);
        if (mPlannedActions.empty())
            mProtocol.SendCommand("voir");
        return;
    }

    int vDepth = 0;
    int vLateral = 0;
    if ((!vHasActiveRendezvous || mPlayerState.mLifeUnits < 500) &&
        FindVisibleResource(Resource::Food, vDepth, vLateral))
    {
        PlanTravel(vDepth, vLateral);
        ChooseAction();
        return;
    }

    for (std::size_t vResource = static_cast<std::size_t>(Resource::Linemate);
         !vSurvivalPriority && !vHasActiveRendezvous && vResource < vRequirements.size();
         ++vResource)
    {
        if (mPlayerState.mInventory[vResource] >= vRequirements[vResource])
            continue;
        if (!FindVisibleResource(static_cast<Resource>(vResource), vDepth, vLateral))
            continue;

        PlanTravel(vDepth, vLateral);
        ChooseAction();
        return;
    }

    if (!vSurvivalPriority &&
        !mRendezvousPeerId.empty() &&
        !mRendezvousLeader &&
        mRendezvousWaitScans < 20)
    {
        if (mRendezvousDirection > 0)
        {
            if (mRendezvousDirection == 3 || mRendezvousDirection == 4)
                mPlannedActions.push_back("gauche");
            else if (mRendezvousDirection == 5)
            {
                mPlannedActions.push_back("gauche");
                mPlannedActions.push_back("gauche");
            }
            else if (mRendezvousDirection == 6 || mRendezvousDirection == 7)
                mPlannedActions.push_back("droite");

            mPlannedActions.push_back("avance");
            mRendezvousDirection = -1;
            mRendezvousWaitScans = 0;
            ChooseAction();
            return;
        }

        ++mRendezvousWaitScans;
        mProtocol.SendCommand("voir");
        return;
    }
    if (mRendezvousWaitScans >= 20)
    {
        mRendezvousPeerId.clear();
        mRendezvousDirection = -1;
        mRendezvousWaitScans = 0;
    }

    if (mTeamStatusSupported && !vSurvivalPriority && (mTeamStatusNeedsRefresh || mObservationCount - mTeamStatusObservation >= 24))
    {
        mProtocol.SendCommand("team_status");
        return;
    }

    const TeamPopulation &vPopulation = mPlayerState.mTeamPopulation;
    const int vTeamPopulation = vPopulation.mPlayers + vPopulation.mEggs + vPopulation.mForksPending;
    if (mTeamStatusSupported &&
        !vSurvivalPriority &&
        mPlayerState.mAvailableConnections == 0 &&
        vPopulation.mEggs == 0 &&
        vPopulation.mForksPending == 0 &&
        vTeamPopulation < 6)
    {
        mProtocol.SendCommand("fork");
        mTeamStatusNeedsRefresh = true;
        return;
    }

    if (mStepsSinceTurn >= 5)
    {
        mProtocol.SendCommand(mTurnLeftNext ? "gauche" : "droite");
        mTurnLeftNext = !mTurnLeftNext;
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

bool PlayerAI::FindVisibleResource(Resource aResource, int &aDepth, int &aLateral) const
{
    int vBestDistance = -1;
    std::size_t vIndex = 0;
    for (int vDepth = 0; vDepth <= mLevel; ++vDepth)
    {
        for (int vLateral = -vDepth; vLateral <= vDepth; ++vLateral, ++vIndex)
        {
            if (vIndex == 0 || vIndex >= mPlayerState.mVision.size())
                continue;
            if (mPlayerState.mVision[vIndex].mResources[static_cast<std::size_t>(aResource)] == 0)
                continue;

            const int vDistance = vDepth + std::abs(vLateral);
            if (vBestDistance != -1 && vDistance >= vBestDistance)
                continue;
            vBestDistance = vDistance;
            aDepth = vDepth;
            aLateral = vLateral;
        }
    }

    return vBestDistance != -1;
}

void PlayerAI::PlanTravel(int aDepth, int aLateral)
{
    mPlannedActions.clear();
    mStepsSinceTurn = 0;
    if (aLateral > 0)
    {
        mPlannedActions.push_back("droite");
        for (int vStep = 0; vStep < aLateral; ++vStep)
            mPlannedActions.push_back("avance");
        mPlannedActions.push_back("gauche");
    }
    else if (aLateral < 0)
    {
        mPlannedActions.push_back("gauche");
        for (int vStep = 0; vStep > aLateral; --vStep)
            mPlannedActions.push_back("avance");
        mPlannedActions.push_back("droite");
    }

    for (int vStep = 0; vStep < aDepth; ++vStep)
        mPlannedActions.push_back("avance");
    return;
}

bool PlayerAI::HasRequiredInventory(const std::array<int, static_cast<std::size_t>(Resource::Count)> &aRequirements) const
{
    for (std::size_t vResource = static_cast<std::size_t>(Resource::Linemate); vResource < aRequirements.size(); ++vResource)
        if (mPlayerState.mInventory[vResource] < aRequirements[vResource])
            return false;
    return true;
}

void PlayerAI::AnnounceLevelStatus(bool aCanLead)
{
    mProtocol.SendCommand(
        "broadcast ZAPPY|PLAYER|" + mTeamName + '|' +
        std::to_string(mLevel) + '|' + mClientId + '|' + (aCanLead ? "1" : "0")
    );
    mAnnouncedLevel = mLevel;
    mAnnouncedResourceReady = aCanLead;
    mLevelStatusObservation = mObservationCount;
    return;
}

void PlayerAI::ProcessBroadcast(const std::string &aLine)
{
    constexpr const char *vPrefix = "message ";
    const std::size_t vDirectionStart = std::char_traits<char>::length(vPrefix);
    const std::size_t vSeparator = aLine.find(',', vDirectionStart);
    if (!aLine.starts_with(vPrefix) || vSeparator == std::string::npos)
        return;

    int vDirection = -1;
    const char *vDirectionBegin = aLine.data() + vDirectionStart;
    const char *vDirectionEnd = aLine.data() + vSeparator;
    const auto [vParsedEnd, vError] = std::from_chars(vDirectionBegin, vDirectionEnd, vDirection);
    if (vError != std::errc() || vParsedEnd != vDirectionEnd || vDirection < 0 || vDirection > 8)
        return;

    std::istringstream vMessageStream(aLine.substr(vSeparator + 1));
    std::array<std::string, 6> vFields;
    for (std::string &vField : vFields)
        if (!std::getline(vMessageStream, vField, '|'))
            return;

    std::string vExtra;
    if (std::getline(vMessageStream, vExtra, '|') ||
        vFields[0] != "ZAPPY" ||
        vFields[1] != "PLAYER" ||
        vFields[4] == mClientId)
        return;

    int vLevel = 0;
    const char *vLevelEnd = vFields[3].data() + vFields[3].size();
    const auto [vParsedLevelEnd, vLevelError] = std::from_chars(vFields[3].data(), vLevelEnd, vLevel);
    if (vLevelError != std::errc() || vParsedLevelEnd != vLevelEnd)
        return;

    int vCanLead = -1;
    const char *vReadyEnd = vFields[5].data() + vFields[5].size();
    const auto [vParsedReadyEnd, vReadyError] = std::from_chars(vFields[5].data(), vReadyEnd, vCanLead);
    if (vReadyError != std::errc() || vParsedReadyEnd != vReadyEnd || (vCanLead != 0 && vCanLead != 1))
        return;

    if (vLevel != mLevel)
    {
        const bool vWasOnTile = mSameTileLevelPeerIds.erase(vFields[4]) > 0;
        mTeamLevelPeerIds.erase(vFields[4]);
        if (mRendezvousPeerId == vFields[4])
        {
            mRendezvousPeerId.clear();
            mRendezvousDirection = -1;
            mRendezvousWaitScans = 0;
            mRendezvousLeader = false;
        }
        if (vWasOnTile)
            mPlayerState.mVision.clear();
        return;
    }

    if (mLevel < 2 || mLevel > 7)
        return;

    mTeamLevelPeerIds[vFields[4]] = mObservationCount;
    if (vDirection == 0)
    {
        const bool vNewSameTilePeer = !mSameTileLevelPeerIds.contains(vFields[4]);
        mSameTileLevelPeerIds[vFields[4]] = mObservationCount;
        if (vNewSameTilePeer)
        {
            mRitualFailed = false;
            mPlayerState.mVision.clear();
        }
        if (vFields[4] == mRendezvousPeerId)
        {
            mRendezvousDirection = 0;
            mRendezvousWaitScans = 0;
        }
    }
    else if (mSameTileLevelPeerIds.erase(vFields[4]) > 0)
    {
        mRitualFailed = false;
        mPlayerState.mVision.clear();
    }

    if (vCanLead == 0)
    {
        if (mRendezvousPeerId == vFields[4])
        {
            mRendezvousPeerId.clear();
            mRendezvousDirection = -1;
            mRendezvousWaitScans = 0;
            mRendezvousLeader = false;
        }
        return;
    }

    const auto &vRequirements = ElevationRequirements[static_cast<std::size_t>(mLevel - 1)];
    const bool vCanLeadTogether = HasRequiredInventory(vRequirements) && mClientId < vFields[4];
    if (vCanLeadTogether)
    {
        if (mRendezvousPeerId.empty() || mRendezvousPeerId > mClientId)
        {
            mRendezvousPeerId.clear();
            mRendezvousLeader = true;
            mRendezvousWaitScans = 0;
        }
        return;
    }

    if (mRendezvousPeerId.empty() || vFields[4] < mRendezvousPeerId)
    {
        mRendezvousPeerId = std::move(vFields[4]);
        mRendezvousDirection = vDirection;
        mRendezvousWaitScans = 0;
        mRendezvousLeader = false;
    }
    else if (vFields[4] == mRendezvousPeerId)
    {
        mRendezvousDirection = vDirection;
        mRendezvousWaitScans = 0;
    }
    return;
}
