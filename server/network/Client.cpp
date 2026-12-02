#include "Client.hpp"


std::string Client::Parse(std::string &aMessage)
{
    this->mBuffer += aMessage;
    // TODO buffer max size
    std::size_t i = this->mBuffer.find('\n');
    if (i == std::string::npos)
        return "";
    std::string vMessage = this->mBuffer.substr(0, i);
    this->mBuffer.erase(0, i + 1);
    return vMessage;
}

void Client::PushCommand(std::unique_ptr<BaseCommand> aCommand)
{
    if (this->mCommands.size() == 10)
        return;
    this->mCommands.push(std::move(aCommand));
    return;
}
