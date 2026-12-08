#pragma once


class Message
{
    public :
        Message() noexcept = default;
        Message(const Message &aOther) noexcept = default;
        Message(Message &&aOther) noexcept = default;

        ~Message() noexcept = default;

        Message &operator=(const Message &aOther) noexcept = default;
        Message &operator=(Message &&aOther) noexcept = default;

        virtual operator std::string() const = 0;
};
