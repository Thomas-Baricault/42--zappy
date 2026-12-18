#pragma once

#include <memory>
#include <string>
#include <tbaricault/cli.hpp>
#include <tbaricault/math.hpp>
#include <unordered_map>

#include "../protocol/Command.hpp"
#include "Direction.hpp"
#include "Inventory.hpp"


class Client;
class Egg;
class Team;


class Trantorian final
{
    private :
        int mId = 0;
        std::string mTeam;
        int mLifeUnits = 1260;
        int mLevel = 1;
        tbaricault::math::Vector2<int> mPos;
        Direction mDirection;
        ::Inventory mInventory;
        bool mFromEgg;

    public:
        static std::unordered_map<int, std::unique_ptr<Trantorian>> mAll;

        Client *mClient = nullptr;

        static Trantorian &New(const std::string &aTeam);
        static Trantorian &New(Egg &aEgg);

        static int Advance(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand);
        static int Broadcast(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand);
        static int ConnectNbr(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand);
        static int Drop(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand);
        static int Fork(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand);
        static int ForkEnd(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand);
        static int Incantation(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand);
        static int IncantationEnd(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand);
        static int Inventory(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand);
        static int Kick(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand);
        static int Left(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand);
        static int Right(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand);
        static int See(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand);
        static int SurvivalStatus(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand);
        static int Take(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand);

        static int Pin(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand);
        static int Plv(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand);
        static int Ppo(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand);

        Trantorian() = delete;
        Trantorian(const Trantorian &) = delete;
        Trantorian(Trantorian &&aOther) noexcept = default;
        Trantorian(std::string aTeam, tbaricault::math::Vector2<int> aPos, bool aFromEgg = false);

        ~Trantorian() noexcept = default;

        Trantorian &operator=(const Trantorian &) = delete;
        Trantorian &operator=(Trantorian &&) = delete;

        bool IsFromEgg() const noexcept;

        int GetId() const noexcept;
        Team &GetTeam() const;
        int GetLifeUnit() const noexcept;
        int GetLevel() const noexcept;
        const tbaricault::math::Vector2<int> &GetPos() const noexcept;
        Direction GetDirection() const noexcept;
        const ::Inventory &GetInventory() const noexcept;

        void Destroy();

        void Move(const tbaricault::math::Vector2<int> &aPos);
        void Move(Direction aDirection);
        void Elevate();

        void Run(int aTime);

        Command Pdi() const;
        Command Pex() const;
        Command Pin() const;
        Command Plv() const;
        Command Pnw() const;
        Command Ppo() const;
};
