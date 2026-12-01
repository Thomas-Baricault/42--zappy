#pragma once

#include <string>
#include <tbaricault/cli.hpp>
#include <unordered_map>

#include "../../game/Game.hpp"
#include "../../game/Trantorian.hpp"


class AiCommand
{
    private:
        using Data = std::unordered_map<
            std::string,
            std::pair<
                std::unique_ptr<AiCommand> (*)(tbaricault::cli::Command &),
                tbaricault::cli::Command &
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

        virtual void Execute(Game &aGame, Trantorian &aTrantorian) = 0;
};
