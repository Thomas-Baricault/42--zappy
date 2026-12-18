#include <array>
#include <span>
#include <stdexcept>
#include <tbaricault/math.hpp>
#include <tbaricault/uniconvert.hpp>
#include <utility>

#include "../game/Direction.hpp"
#include "../game/Egg.hpp"
#include "../game/Incantation.hpp"
#include "../game/Map.hpp"
#include "../game/Team.hpp"
#include "../game/Trantorian.hpp"
#include "../protocol/Response.hpp"
#include "Client.hpp"
#include "Server.hpp"


tbaricault::cli::Command &Client::AiCli()
{
    static tbaricault::cli::Command vCli = tbaricault::cli::Command(false)
        .add(Command::Advance().GetCommand())
        .add(Command::Broadcast().GetCommand())
        .add(Command::ConnectNbr().GetCommand())
        .add(Command::TeamStatus().GetCommand())
        .add(Command::Drop().GetCommand())
        .add(Command::Fork().GetCommand())
        .add(Command::Incantation().GetCommand())
        .add(Command::Inventory().GetCommand())
        .add(Command::Kick().GetCommand())
        .add(Command::Left().GetCommand())
        .add(Command::Right().GetCommand())
        .add(Command::See().GetCommand())
        .add(Command::SurvivalStatus().GetCommand())
        .add(Command::Take().GetCommand());
    return vCli;
}

tbaricault::cli::Command &Client::GraphicCli()
{
    static tbaricault::cli::Command vCli = tbaricault::cli::Command(false)
        .add(Command::Bct().GetCommand())
        .add(Command::Mct().GetCommand())
        .add(Command::Mgn().GetCommand())
        .add(Command::Mrz().GetCommand())
        .add(Command::Msz().GetCommand())
        .add(Command::Pin().GetCommand())
        .add(Command::Plv().GetCommand())
        .add(Command::Ppo().GetCommand())
        .add(Command::Sgt().GetCommand())
        .add(Command::Sst().GetCommand())
        .add(Command::Tna().GetCommand());
    return vCli;
}

void Client::Destroy()
{
    if (this->mPendingIncantation)
    {
        this->mPendingIncantation->Cancel();
        this->mPendingIncantation.reset();
    }
    this->mIncanting = false;
    if (*this)
    {
        this->close();
        if (this->mTrantorian)
        {
            this->mTrantorian->mClient = nullptr;
            this->mTrantorian->Destroy();
        }
    }
    return;
}

bool Client::IsIncanting() const noexcept
{
    return this->mIncanting;
}

void Client::SetIncanting(bool aIncanting) noexcept
{
    this->mIncanting = aIncanting;
    return;
}

std::shared_ptr<Incantation> Client::GetPendingIncantation() const noexcept
{
    return this->mPendingIncantation;
}

void Client::SetPendingIncantation(std::shared_ptr<Incantation> aIncantation) noexcept
{
    this->mPendingIncantation = std::move(aIncantation);
    return;
}

void Client::PushCommand(Command aCommand)
{
    if (this->mCommands.size() < 10)
        this->mCommands.push(std::move(aCommand));
    return;
}

void Client::Parse(std::string &aMessage)
{
    try
    {
        this->mBuffer += aMessage;
        if (this->mBuffer.size() > Client::mMaxBufferSize)
            this->Destroy();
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
                    {
                        this->mType = Type::Graphic;
                        auto &vMap = Map::Instance();
                        this->send(vMap.Msz());
                        this->send(Server::Instance().Sgt());
                        for (int y = 0; y < vMap.GetSize().y; y++)
                            for (int x = 0; x < vMap.GetSize().x; x++)
                                this->send(vMap[{x, y}].Bct());
                        for (const auto &[_, vTeam] : Team::mAll)
                            this->send(vTeam->Tna());
                        for (const auto &[_, vTrantorian] : Trantorian::mAll)
                            this->send(vTrantorian->Pnw());
                        for (const auto &[_, vEgg] : Egg::mAll)
                            this->send(vEgg->Enw());
                    }
                    else
                    {
                        this->mType = Type::Ai;
                        Trantorian &vTrantorian = Team::mAll.at(aMessage)->GetTrantorian();
                        this->mTrantorian = &vTrantorian;
                        vTrantorian.mClient = this;
                        Server::Instance().PushEvent(vTrantorian.Pnw());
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
                    tbaricault::cli::Command &vCli = this->mType == Client::Type::Ai
                        ? Client::AiCli()
                        : Client::GraphicCli();
                    vCli.reset();
                    if (this->mType == Client::Type::Ai && aMessage.starts_with("broadcast ") && aMessage.size() > 10)
                    {
                        const std::array<std::string, 2> vArgs{"broadcast", aMessage.substr(10)};
                        tbaricault::cli::Context vContext(std::span<const std::string>{vArgs});
                        this->PushCommand(vCli
                            .parse(vContext)
                            .setData(this)
                        );
                        break;
                    }
                    tbaricault::cli::Context vContext(aMessage);
                    if (vContext.getArgc() == 0)
                        break;
                    this->PushCommand(vCli
                        .parse(vContext)
                        .setData(this)
                    );
                    break;
                }
            }
        }
    }
    catch (const std::bad_alloc &)
    {
        throw;
    }
    catch (const tbaricault::cli::Command::ParsingError &e)
    {
        if (this->mType == Type::Ai)
            this->send(Response::Ko());
        else if (e.getCommand().getName().empty())
            this->send(Command(Command::Suc()));
        else
            this->send(Command(Command::Sbp()));
    }
    catch (const std::exception &)
    {
        if (this->mType == Type::Ai)
            this->Destroy();
        else
            this->send(Command(Command::Smg())
                .SetArg("M", std::string("ERROR")));
    }
    return;
}

void Client::Run(int aTime)
{
    while (*this && aTime)
    {
        try
        {
            int vUsed = aTime;
            if (this->mTrantorian)
                vUsed = std::min(vUsed, this->mTrantorian->GetLifeUnit());
            if (!this->mCommands.empty())
            {
                auto &vCommand = this->mCommands.front();
                vUsed = vCommand.Consume(vUsed);
                if (vCommand.IsReady())
                {
                    Command vExecuted = vCommand;
                    this->mCommands.pop();
                    vCommand.GetCommand().getCallback()({}, vExecuted.GetCommand());
                }
            }
            if (this->mTrantorian)
                this->mTrantorian->Run(vUsed);
            aTime -= vUsed;
        }
        catch (const std::exception &)
        {
            if (this->mType == Type::Ai)
                this->Destroy();
            else
                this->send(Command(Command::Smg())
                    .SetArg("M", std::string("ERROR")));
        }
    }
    return;
}
