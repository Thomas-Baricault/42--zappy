#include <stdexcept>
#include <tbaricault/math.hpp>
#include <tbaricault/uniconvert.hpp>

#include "../game/Map.hpp"
#include "../game/Team.hpp"
#include "../game/Trantorian.hpp"
#include "../protocol/Response.hpp"
#include "Client.hpp"


tbaricault::cli::Command &Client::AiCli()
{
    static tbaricault::cli::Command vCli = tbaricault::cli::Command(false)
        .add(std::move(Command::Advance().GetCommand()))
        .add(std::move(Command::Broadcast().GetCommand()))
        .add(std::move(Command::ConnectNbr().GetCommand()))
        .add(std::move(Command::Drop().GetCommand()))
        .add(std::move(Command::Fork().GetCommand()))
        .add(std::move(Command::Incantation().GetCommand()))
        .add(std::move(Command::Inventory().GetCommand()))
        .add(std::move(Command::Kick().GetCommand()))
        .add(std::move(Command::Left().GetCommand()))
        .add(std::move(Command::Right().GetCommand()))
        .add(std::move(Command::See().GetCommand()))
        .add(std::move(Command::Take().GetCommand()));
    return vCli;
}

tbaricault::cli::Command &Client::GraphicCli()
{
    static tbaricault::cli::Command vCli = tbaricault::cli::Command(false);
    return vCli;
}

Trantorian &Client::GetTrantorian() const
{
    return *Trantorian::mAll.at(this->mTrantorian);
}

void Client::Parse(std::string &aMessage)
{
    try
    {
        this->mBuffer += aMessage;
        if (this->mBuffer.size() > Client::mMaxBufferSize)
            this->close();
        while (*this)
        {
            std::size_t i = this->mBuffer.find('\n');
            if (i == std::string::npos)
                break;
            aMessage = this->mBuffer.substr(0, i);
            this->mBuffer.erase(0, i + 1);
            switch (this->mType)
            {
                case Type::Unknown:
                {
                    if (aMessage == "GRAPHIC")
                        this->mType = Type::Graphic;
                    else
                    {
                        this->mType = Type::Ai;
                        Trantorian &vTrantorian = Trantorian::New(aMessage);
                        this->mTrantorian = vTrantorian.GetId();
                        vTrantorian.mClient = this;
                        this->send(
                            tbaricault::uniconvert::convert<
                                int,
                                std::string
                            >(vTrantorian.GetTeam().GetFree()) + '\n'
                        );
                        this->send(
                            tbaricault::uniconvert::convert<
                                tbaricault::math::Vector2<int>,
                                std::string
                            >(Map::Instance().GetSize()) + '\n'
                        );
                    }
                    break;
                }
                case Client::Type::Ai:
                case Client::Type::Graphic:
                {
                    if (this->mCommands.size() == 10)
                        break;
                    tbaricault::cli::Context vContext(aMessage);
                    if (vContext.getArgc() == 0)
                    {
                        this->close();
                        break;
                    }
                    tbaricault::cli::Command &vCli = this->mType == Client::Type::Ai
                        ? Client::AiCli()
                        : Client::GraphicCli();
                    vCli.reset();
                    this->mCommands.push(vCli.parse(vContext));
                    break;
                }
            }
        }
    }
    catch (const std::bad_alloc &e)
    {
        throw e;
    }
    catch (const std::exception &)
    {
        this->close();
    }
    return;
}

void Client::Run(int aTime)
{
    while (aTime)
    {
        int vUsed = aTime;
        if (!this->mCommands.empty())
            vUsed = this->mCommands.front().Consume(aTime);
        if (!this->GetTrantorian().Run(vUsed))
        {
            this->mTrantorian = -1;
            this->send(Response::Dead());
            this->close();
            break;
        }
        if (this->mCommands.empty())
            break;
        aTime -= vUsed;
        const auto &vCommand = this->mCommands.front();
        if (vCommand.IsReady())
        {
            try
            {
                vCommand.GetCommand().getCallback()({}, vCommand.GetCommand());
                this->mCommands.pop();
            }
            catch (const std::bad_alloc &e)
            {
                throw e;
            }
            catch (const std::exception &)
            {
                this->close();
                break;
            }
        }
    }
    return;
}
