#include <tbaricault/uniconvert.hpp>

#include "Response.hpp"


Response Response::Dead()
{
    return Response("mort");
}

Response Response::Incantation()
{
    return Response("elevation en cours");
}

Response Response::Ko()
{
    return Response("ko");
}

Response Response::Level(int aLevel)
{
    return Response("niveau actuel : " + tbaricault::uniconvert::convert<int, std::string>(aLevel));
}

Response Response::Message(int aFrom, const std::string &aMessage)
{
    return Response(
        "message " +
        tbaricault::uniconvert::convert<int, std::string>(aFrom) +
        ',' +
        aMessage
    );
}

Response Response::Move(int aFrom)
{
    return Response(
        "deplacement " +
        tbaricault::uniconvert::convert<int, std::string>(aFrom)
    );
}

Response Response::Ok()
{
    return Response("ok");
}

Response Response::Welcome()
{
    return Response("BIENVENUE");
}


Response::Response(std::string aData) noexcept
    : mData(std::move(aData))
{
    return;
}


Response::operator std::string() const
{
    return this->mData + '\n';
}
