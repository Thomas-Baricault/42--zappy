#pragma once

#include <memory>
#include <string>
#include <tbaricault/cli.hpp>
#include <queue>
#include <unordered_map>

#include "../../game/Game.hpp"
#include "../../game/Trantorian.hpp"
#include "../events/Event.hpp"
#include "../responses/Response.hpp"


class BaseCommand
{
    protected:
        int mDelay;
        tbaricault::cli::Command mCommand;

    public:
        using Data = std::unordered_map<
            std::string,
            std::pair<
                std::unique_ptr<BaseCommand> (*)(tbaricault::cli::Command &),
                const tbaricault::cli::Command &(*)()
            >
        >;

        static Data mAiCommands;
        static Data mGraphicCommands;

        template<typename... T>
        static const Data &GetData();

        BaseCommand() = delete;
        BaseCommand(const BaseCommand &aOther) noexcept = default;
        BaseCommand(BaseCommand &&aOther) noexcept = default;
        BaseCommand(int aDelay, tbaricault::cli::Command aCommand = {}) noexcept;

        virtual ~BaseCommand() = default;

        BaseCommand &operator=(const BaseCommand &aOther) noexcept = default;
        BaseCommand &operator=(BaseCommand &&aOther) noexcept = default;

        operator std::string() const;

        bool IsReady() const noexcept;

        int Consume(int aTime) noexcept;
        virtual std::unique_ptr<Response> Execute(std::queue<std::unique_ptr<Event>> &aEvents, Game &aGame, Trantorian &aTrantorian) = 0;
};


#include "BaseCommand.tpp"
