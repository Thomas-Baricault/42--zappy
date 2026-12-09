#pragma once

#include <memory>
#include <set>
#include <string>
#include <unordered_map>


class Egg;
class Trantorian;


class Team final
{
    private :
        std::string mName;
        int mLimit;
        std::set<int> mEggs;
        std::set<int> mTrantorians;

    public :
        static std::unordered_map<std::string, std::unique_ptr<Team>> mAll;

        static Team &New(const std::string &aName, int aLimit);

        Team() = delete;
        Team(const Team &) = delete;
        Team(Team &&aOther) noexcept = default;
        Team(std::string aName, int aLimit) noexcept;

        ~Team() noexcept = default;

        Team &operator=(const Team &) = delete;
        Team &operator=(Team &&) = delete;

        const std::string &GetName() const noexcept;
        int GetFree() const noexcept;

        void IncreaseLimit() noexcept;
        void DecreaseLimit() noexcept;

        void Register(Egg &aEgg);
        void Register(Trantorian &aTrantorian);
        void Unregister(Egg &aEgg);
        void Unregister(Trantorian &aTrantorian);
};
