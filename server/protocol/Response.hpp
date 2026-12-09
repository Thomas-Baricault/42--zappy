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
        static Response Welcome();
        static Response Ko();
        static Response Ok();
        static Response Dead();
        static Response Move(Direction aFrom);
        static Response Message(int aFrom, const std::string &aMessage);

        Response() = delete;
        Response(const Response &aOther) = default;
        Response(Response &&aOther) noexcept = default;
        Response(std::string aData) noexcept;

        ~Response() noexcept = default;

        Response &operator=(const Response &aOther) = default;
        Response &operator=(Response &&aOther) noexcept = default;

        virtual operator std::string() const override;
};
