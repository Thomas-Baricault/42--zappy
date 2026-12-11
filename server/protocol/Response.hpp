#pragma once

#include <string>

#include "../game/Direction.hpp"
#include "Message.hpp"


class Response final
    : public Message
{
    private :
        std::string mData;

    public :
        static Response Dead();
        static Response Incantation();
        static Response Ko();
        static Response Level(int aLevel);
        static Response Message(int aFrom, const std::string &aMessage);
        static Response Move(Direction aFrom);
        static Response Ok();
        static Response Welcome();

        Response() = delete;
        Response(const Response &aOther) = default;
        Response(Response &&aOther) noexcept = default;
        Response(std::string aData) noexcept;

        ~Response() noexcept = default;

        Response &operator=(const Response &aOther) = default;
        Response &operator=(Response &&aOther) noexcept = default;

        virtual operator std::string() const override;
};
