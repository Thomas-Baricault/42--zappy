#pragma once

#include <array>
#include <deque>
#include <string>
#include <unordered_map>

#include "../Audio/AudioManager.hpp"
#include "../Protocol/ClientProtocol.hpp"
#include "../Protocol/PlayerState.hpp"


class PlayerAI
{
    private :
        bool ProcessMessage(const ProtocolMessage &aMessage);
        void ChooseAction();
        bool FindVisibleResource(Resource aResource, int &aDepth, int &aLateral) const;
        void PlanTravel(int aDepth, int aLateral);
        bool HasRequiredInventory(const std::array<int, static_cast<std::size_t>(Resource::Count)> &aRequirements) const;
        void AnnounceLevelStatus(bool aCanLead);
        void ProcessBroadcast(const std::string &aLine);
        void HandleElevation(const std::string &aLine);

        ClientProtocol &mProtocol;
        AudioManager mAudio;
        std::string mTeamName;
        std::string mClientId;
        PlayerState mPlayerState;
        std::deque<std::string> mPlannedActions;
        std::unordered_map<std::string, int> mTeamLevelPeerIds;
        std::unordered_map<std::string, int> mSameTileLevelPeerIds;
        std::string mRendezvousPeerId;
        int mLevel;
        int mStepsSinceTurn;
        int mAnnouncedLevel;
        int mLevelStatusObservation;
        int mGatherWaitScans;
        int mTeamStatusObservation;
        int mLifeStatusObservation;
        int mRendezvousDirection;
        int mRendezvousWaitScans;
        int mObservationCount;
        int mRitualFailureObservation;
        bool mAlive;
        bool mRitualFailed;
        bool mTurnLeftNext;
        bool mAnnouncedResourceReady;
        bool mRendezvousLeader;
        bool mTeamStatusNeedsRefresh;
        bool mLifeStatusNeedsRefresh;
        bool mTeamStatusSupported;
        bool mSurvivalStatusSupported;
        bool mSurvivalMode;

    public :
        PlayerAI(ClientProtocol &aProtocol, const std::string &aTeamName);

        void Run();
};
