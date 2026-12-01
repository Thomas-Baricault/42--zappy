#pragma once


class Map final
{
    public :
        Map() = delete;
        Map(Map &&aOther) noexcept = default;
        ~Map() noexcept = default;


        Map &operator=(Map &&aOther) noexcept = default;
};
