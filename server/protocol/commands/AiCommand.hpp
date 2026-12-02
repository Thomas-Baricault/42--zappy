#pragma once

#include <string>
#include <tbaricault/cli.hpp>
#include <queue>
#include <unordered_map>

#include "../../game/Game.hpp"
#include "../../game/Trantorian.hpp"
#include "../events/Event.hpp"
#include "../responses/Response.hpp"


class AiCommand
{
    private:
        using Data = std::unordered_map<
            std::string,
            std::pair<
                std::unique_ptr<AiCommand> (*)(tbaricault::cli::Command &),
                const tbaricault::cli::Command &
            >
        >;

    protected :
        int mDelay;

    public :
        static const Data &GetAll();

        AiCommand() = delete;
        AiCommand(const AiCommand &aOther) noexcept = default;
        AiCommand(AiCommand &&aOther) noexcept = default;
        AiCommand(int aDelay);

        virtual ~AiCommand() = default;

        AiCommand &operator=(const AiCommand &aOther) noexcept = default;
        AiCommand &operator=(AiCommand &&aOther) noexcept = default;

        virtual Response Execute(Game &aGame, Trantorian &aTrantorian, std::queue<Event>& aEvents) = 0;
};
