#pragma once

#include <memory>
#include <set>
#include <string>
#include <unordered_map>

#include "Trantorian.hpp"


class Team final
{
    private :
        std::string mName;
        int mLimit;
        std::set<int> mTrantorians;

    public :
        static std::unordered_map<std::string, std::shared_ptr<Team>> mAll;

        static std::shared_ptr<Team> New(const std::string &aName, int aLimit);

        Team() = delete;
        Team(const Team &) = delete;
        Team(Team &&aOther) noexcept = default;
        Team(std::string aName, int aLimit) noexcept;

        ~Team() noexcept = default;

        Team &operator=(const Team &) = delete;
        Team &operator=(Team &&) = delete;

        int GetFree() const noexcept;

        std::shared_ptr<Trantorian> Register();
        void Unregister(int aId);
};
