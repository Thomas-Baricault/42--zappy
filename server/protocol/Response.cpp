#include "Response.hpp"


Response Response::Ok()
{
    return Response("ok");
}

Response Response::Ko()
{
    return Response("ko");
}


Response::Response(std::string aData) noexcept
    : mData(std::move(aData))
{
    return;
}


Response::operator std::string() const
{
    return this->mData;
}
