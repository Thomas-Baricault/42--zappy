#pragma once

#include "../Protocol/ClientProtocol.hpp"
#include "../Protocol/PlayerState.hpp"


class PlayerAI
{
    private :
        bool ProcessMessage(const ProtocolMessage &aMessage);
        void ChooseAction();

        ClientProtocol &mProtocol;
        PlayerState mPlayerState;
        int mLevel;
        int mStepsSinceTurn;
        bool mAlive;

    public :
        explicit PlayerAI(ClientProtocol &aProtocol);

        void Run();
};
