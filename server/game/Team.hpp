#pragma once

#include <memory>
#include <set>
#include <string>
#include <tbaricault/cli.hpp>
#include <unordered_map>

#include "../protocol/Command.hpp"


class Egg;
class Trantorian;


class Team final
{
    private :
        std::string mName;
        int mLimit;
        std::set<int> mEggs;
        std::set<int> mTrantorians;
        std::set<int> mForkReservations;
        int mVictoryPoints = 0;

    public :
        static std::unordered_map<std::string, std::unique_ptr<Team>> mAll;

        static Team &New(const std::string &aName, int aLimit);
        static void CheckWin();

        static int Tna(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand);
        static int Status(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand);

        Team() = delete;
        Team(const Team &) = delete;
        Team(Team &&aOther) noexcept = default;
        Team(std::string aName, int aLimit);

        ~Team() noexcept = default;

        Team &operator=(const Team &) = delete;
        Team &operator=(Team &&) = delete;

        bool HasWin() const noexcept;

        const std::string &GetName() const noexcept;
        int GetFree() const noexcept;
        std::string GetStatus() const;

        Trantorian &GetTrantorian() const;
        bool ReserveFork(int aTrantorianId);
        bool CompleteFork(int aTrantorianId) noexcept;

        void Register(Egg &aEgg);
        void Register(Trantorian &aTrantorian);
        void Unregister(Egg &aEgg);
        void Unregister(Trantorian &aTrantorian);

        void ReachMaxLevel() noexcept;

        Command Tna() const;
};
