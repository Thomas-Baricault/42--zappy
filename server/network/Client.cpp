#include <tbaricault/uniconvert.hpp>

#include "../protocol/responses/ResponseKo.hpp"
#include "Client.hpp"


bool Client::Parse(std::string &aMessage, std::string &aResult)
{
    this->mBuffer += aMessage;
    // TODO buffer max size
    std::size_t i = this->mBuffer.find('\n');
    if (i == std::string::npos)
        return false;
    aResult = this->mBuffer.substr(0, i);
    this->mBuffer.erase(0, i + 1);
    return true;
}

void Client::PushCommand(std::unique_ptr<BaseCommand> aCommand)
{
    if (this->mCommands.size() == 10)
        return;
    this->mCommands.push(std::move(aCommand));
    return;
}

void Client::Run(std::queue<std::unique_ptr<Event>> &aEvents, int aTime)
{
    while (aTime && !this->mCommands.empty())
    {
        auto &vCommand = *this->mCommands.front();
        aTime = vCommand.Consume(aTime);
        if (vCommand.IsReady())
        {
            std::unique_ptr<Response> vResponse = vCommand.Execute(aEvents, *this->mTrantorian);
            this->mCommands.pop();
            if (vResponse)
                this->send(static_cast<std::string>(*vResponse) + '\n');
        }
    }
    return;
}

void Client::InitAi(Game &aGame, const std::string &aTeam)
{
    if (!aGame.mTeams.contains(aTeam))
    {
        this->send(ResponseKo());
        return;
    }
    this->mType = Type::Ai;
    this->mTrantorian = std::make_shared<Trantorian>(aGame, aTeam);
    // TODO <nb-client>\n
    this->send(tbaricault::uniconvert::convert<tbaricault::math::Vector2<int>, std::string>((*this->mTrantorian).GetPos()) + '\n');
    return;
}

void Client::InitGraphic(Game &aGame)
{
    this->mType = Type::Graphic;
    (void)aGame;
    return;
}
