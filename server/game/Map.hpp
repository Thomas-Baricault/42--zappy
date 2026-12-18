#pragma once

#include <tbaricault/cli.hpp>
#include <tbaricault/math.hpp>
#include <vector>

#include "../protocol/Command.hpp"
#include "Cell.hpp"


class Map final
{
    private :
        tbaricault::math::Vector2<int> mSize;
        std::vector<std::vector<Cell>> mData;

    public :
        static Map &Instance();

        static int Bct(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand);
        static int Mct(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand);
        static int Mgn(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand);
        static int Mrz(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand);
        static int Msz(const tbaricault::cli::Context &aContext, const tbaricault::cli::Command &aCommand);

        Map() noexcept = default;
        Map(const Map &) = delete;
        Map(Map &&aOther) noexcept;

        ~Map() noexcept = default;

        Map &operator=(const Map &) = delete;
        Map &operator=(Map &&aOther) noexcept;

        const Cell& operator[](const tbaricault::math::Vector2<int> &aPos) const;
        Cell& operator[](const tbaricault::math::Vector2<int> &aPos);

        const tbaricault::math::Vector2<int> &GetSize() const noexcept;

        tbaricault::math::Vector2<int> RandomPos() const noexcept;
        tbaricault::math::Vector2<int> Clamp(tbaricault::math::Vector2<int> aPos) const noexcept;

        void Resize(const tbaricault::math::Vector2<int> &aSize);
        void Generate();
        void Replenish();

        Command Msz() const;
};
