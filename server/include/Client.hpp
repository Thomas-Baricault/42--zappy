#pragma once


#include <tbaricault/sockets.hpp>

#include "game/Trantorian.hpp"


class Client
    : public tbaricault::sockets::tcp::Client
{

    public :
        using tbaricault::sockets::tcp::Client::Client;


        Client() noexcept = default;
        Client(const Client &) = delete;
        Client(Client &&aOther) noexcept = default;

        virtual ~Client() noexcept = default;

        Client &operator=(const Client &) = delete;
        Client &operator=(Client &&aOther) noexcept = default;


    private :
        game::Trantorian mTrantorian;
};
