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

void Client::Run(std::queue<std::unique_ptr<Event>> &aEvents, Game &aGame, int aTime)
{
    while (aTime && !this->mCommands.empty())
    {
        auto &vCommand = *this->mCommands.front();
        aTime = vCommand.Consume(aTime);
        if (vCommand.IsReady())
        {
            std::unique_ptr<Response> vResponse = vCommand.Execute(aEvents, aGame, this->mTrantorian);
            this->mCommands.pop();
            if (vResponse)
                this->send(static_cast<std::string>(*vResponse) + '\n');
        }
    }
    return;
}

void Client::InitAi(Game &aGame, std::string aTeam)
{
    if (!aGame.mTeams.contains(aTeam))
    {
        this->send("Error: invalid team name");
        return;
    }
    this->mType = Type::Ai;
    this->mTeam = aTeam;
    return;
}

void Client::InitGraphic(Game &aGame)
{
    this->mType = Type::Graphic;
    (void)aGame;
    return;
}
