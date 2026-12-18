#include "ZappyWindow.hpp"

#include <charconv>
#include <iostream>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <sstream>
#include <stdexcept>
#include <utility>
#include <vector>

#include "../../common/Colors.hpp"


using namespace ultralight;

static volatile std::sig_atomic_t gSigintReceived = 0;
static void handleSigint(int)
{
    gSigintReceived = 1;
}

static std::string EscapeJavaScriptString(const std::string &aValue)
{
	std::string vEscaped;
	vEscaped.reserve(aValue.size());
	for (unsigned char vCharacter : aValue)
	{
		switch (vCharacter)
		{
			case '\\': vEscaped += "\\\\"; break;
			case '"': vEscaped += "\\\""; break;
			case '\n': vEscaped += "\\n"; break;
			case '\r': vEscaped += "\\r"; break;
			case '\t': vEscaped += "\\t"; break;
			default:
				if (vCharacter < 0x20)
				{
					static constexpr char vHex[] = "0123456789abcdef";
					vEscaped += "\\u00";
					vEscaped += vHex[vCharacter >> 4];
					vEscaped += vHex[vCharacter & 0x0f];
				}
				else
					vEscaped += static_cast<char>(vCharacter);
				break;
		}
	}
	return vEscaped;
}

ZappyWindow::ZappyWindow(TcpConnection &aConnection, std::string aHostname, std::uint16_t aPort)
	: mConnection(aConnection)
	, mHostname(std::move(aHostname))
	, mPort(aPort)
	, mToClose(false)
	, mConnectionActive(true)
	, mHandshakeComplete(false)
	, mWebReady(false)
{
    std::signal(SIGINT, handleSigint);

	Platform::instance().set_file_system(GetPlatformFileSystem("./gfx/web/dist/"));

	Settings settings;
	settings.file_system_path = "./gfx/web/dist/";
	settings.force_cpu_renderer = true;
	mApp = App::Create(settings);
	mApp->set_listener(this);

	auto flags = static_cast<WindowFlags>(
		static_cast<uint32_t>(WindowFlags::Titled) |
		static_cast<uint32_t>(WindowFlags::Resizable) |
		static_cast<uint32_t>(WindowFlags::Hidden)
	);
	mWindow = Window::Create(mApp->main_monitor(), 1280, 720, false, flags);
	mWindow->SetTitle("Zappy GFX");

	mPanel = mWindow->AddPanel();
	mPanel->view()->set_view_listener(this);
	mPanel->view()->LoadURL("file:///index.html");

	mWindow->set_listener(this);
	mWindow->ShowWhenReady();
}

ZappyWindow::~ZappyWindow() noexcept
{
	CloseConnection();
	if (mApp)
        mApp->set_listener(nullptr);
    if (mWindow)
        mWindow->set_listener(nullptr);
    if (mPanel) {
        mPanel->view()->set_view_listener(nullptr);
	}
	mApp = nullptr;
	mWindow = nullptr;
	mPanel = nullptr;
}



void ZappyWindow::Run()
{
	mApp->Run();
}

void ZappyWindow::Quit()
{
    // if (mPanel)
        // mPanel->view()->LoadURL("about:blank"); // Stoppe le JS / requestAnimationFrame avant de détruire la fenêtre
    if (mApp)
        mApp->Quit();
}

void ZappyWindow::OnUpdate()
{
	PollServer();
	FlushWebEvents();
	if (gSigintReceived)
	{
		gSigintReceived = 0;
		if (mToClose == true)
		{
			std::fflush(stdout);
			std::_Exit(0);
		}
	}
}

void ZappyWindow::OnClose(Window *aWindow)
{
	(void)aWindow;
	mToClose = true;
	CloseConnection();
}

void ZappyWindow::OnResize(Window *aWindow, double aWidth, double aHeight)
{
	(void)aWindow;
	(void)aWidth;
	(void)aHeight;
}

void ZappyWindow::OnAddConsoleMessage(View *aCaller, const ConsoleMessage &aMsg)
{
	std::string vMessage = aMsg.message().utf8().data();
	if (vMessage == "ZAPPY_READY")
	{
		mWebReady = true;
		return;
	}
	static constexpr char vCommandPrefix[] = "ZAPPY_COMMAND ";
	if (vMessage.rfind(vCommandPrefix, 0) == 0)
	{
		HandleMonitorCommand(vMessage.substr(sizeof(vCommandPrefix) - 1));
		return;
	}
	static constexpr char vAudioPrefix[] = "ZAPPY_AUDIO ";
	if (vMessage.rfind(vAudioPrefix, 0) == 0)
	{
		HandleAudioCommand(vMessage.substr(sizeof(vAudioPrefix) - 1));
		return;
	}
	std::cout << "[JS] " << vMessage << " (" << aMsg.source_id().utf8().data() << ":" << aMsg.line_number() << ")\n";
	(void)aCaller;
}

void ZappyWindow::PollServer()
{
	if (!mConnectionActive)
		return;

	try
	{
		std::optional<std::string> vData = mConnection.ReceiveAvailable();
		if (!vData)
			return;
		mReceiveBuffer += *vData;
		if (mReceiveBuffer.size() > 1024 * 1024)
			throw std::runtime_error("Server message buffer exceeded 1 MiB.");

		std::size_t vNewline = mReceiveBuffer.find('\n');
		while (vNewline != std::string::npos)
		{
			std::string vLine = mReceiveBuffer.substr(0, vNewline);
			mReceiveBuffer.erase(0, vNewline + 1);
			if (!vLine.empty() && vLine.back() == '\r')
				vLine.pop_back();
			if (!mHandshakeComplete)
			{
				if (vLine != "BIENVENUE")
					throw std::runtime_error("Unexpected server greeting : " + vLine);
				mConnection.Send("GRAPHIC\n");
				mHandshakeComplete = true;
				SendToWeb("status", "Connected to " + mHostname + ":" + std::to_string(mPort));
			}
			else if (!vLine.empty())
				SendToWeb("line", vLine);
			vNewline = mReceiveBuffer.find('\n');
		}
	}
	catch (const std::runtime_error &aError)
	{
		SendToWeb("status", std::string("Connection lost : ") + aError.what());
		CloseConnection();
	}
}

void ZappyWindow::HandleAudioCommand(const std::string &aMessage)
{
	if (aMessage == "BGM_START")
		mAudio.StartBgm();
	else if (aMessage == "MUTE")
		mAudio.SetMuted(true);
	else if (aMessage == "UNMUTE")
		mAudio.SetMuted(false);
	else
	{
		static constexpr char vSfxPrefix[] = "SFX ";
		if (aMessage.rfind(vSfxPrefix, 0) == 0)
			mAudio.PlaySfx(aMessage.substr(sizeof(vSfxPrefix) - 1));
	}
}

void ZappyWindow::HandleMonitorCommand(const std::string &aMessage)
{
	std::istringstream vInput(aMessage);
	std::string vCommand;
	std::vector<std::string> vArguments;
	vInput >> vCommand;
	for (std::string vArgument; vInput >> vArgument;)
		vArguments.push_back(std::move(vArgument));

	const auto vIsInteger = [](const std::string &aValue)
	{
		int vParsed = 0;
		const char *vEnd = aValue.data() + aValue.size();
		const auto [vParsedEnd, vError] = std::from_chars(aValue.data(), vEnd, vParsed);
		return vError == std::errc() && vParsedEnd == vEnd && vParsed >= 0;
	};
	const auto vIsPositiveInteger = [](const std::string &aValue)
	{
		int vParsed = 0;
		const char *vEnd = aValue.data() + aValue.size();
		const auto [vParsedEnd, vError] = std::from_chars(aValue.data(), vEnd, vParsed);
		return vError == std::errc() && vParsedEnd == vEnd && vParsed > 0;
	};
	const auto vIsMapDimension = [](const std::string &aValue)
	{
		int vParsed = 0;
		const char *vEnd = aValue.data() + aValue.size();
		const auto [vParsedEnd, vError] = std::from_chars(aValue.data(), vEnd, vParsed);
		return vError == std::errc() && vParsedEnd == vEnd && vParsed >= 1 && vParsed <= 60;
	};
	const auto vHasNoArguments = [&vArguments]
	{
		return vArguments.empty();
	};
	const bool vIsReadCommand = (vCommand == "msz" || vCommand == "mct" || vCommand == "mgn" || vCommand == "tna" || vCommand == "sgt") && vHasNoArguments();
	const bool vIsTileRequest = vCommand == "bct" && vArguments.size() == 2 && vIsInteger(vArguments[0]) && vIsInteger(vArguments[1]);
	const bool vIsPlayerRequest = (vCommand == "ppo" || vCommand == "plv" || vCommand == "pin") && vArguments.size() == 1 && vIsInteger(vArguments[0]);
	const bool vIsTimeUpdate = vCommand == "sst" && vArguments.size() == 1 && vIsPositiveInteger(vArguments[0]);
	const bool vIsMapResize = vCommand == "mrz" && vArguments.size() == 2 && vIsMapDimension(vArguments[0]) && vIsMapDimension(vArguments[1]);
	if (!(vIsReadCommand || vIsTileRequest || vIsPlayerRequest || vIsTimeUpdate || vIsMapResize))
	{
		SendToWeb("status", "Unsupported or invalid monitor command");
		return;
	}
	if (!mConnectionActive || !mHandshakeComplete)
	{
		SendToWeb("status", "The server connection is not ready");
		return;
	}

	std::string vRequest = vCommand;
	for (const std::string &vArgument : vArguments)
		vRequest += ' ' + vArgument;
	vRequest += '\n';
	try
	{
		mConnection.Send(vRequest);
	}
	catch (const std::runtime_error &aError)
	{
		SendToWeb("status", std::string("Failed to send monitor request : ") + aError.what());
		CloseConnection();
	}
}

void ZappyWindow::SendToWeb(const std::string &aEvent, const std::string &aData)
{
	mWebEvents.emplace_back(aEvent, aData);
}

void ZappyWindow::FlushWebEvents()
{
	if (!mWebReady || !mPanel)
		return;
	while (!mWebEvents.empty())
	{
		const auto &[vEvent, vData] = mWebEvents.front();
		std::string vScript = "window.dispatchEvent(new CustomEvent(\"zappy:" + EscapeJavaScriptString(vEvent) + "\", { detail: \"" + EscapeJavaScriptString(vData) + "\" }));";
		mPanel->view()->EvaluateScript(vScript.c_str());
		mWebEvents.pop_front();
	}
}

void ZappyWindow::CloseConnection()
{
	if (mConnectionActive)
	{
		mConnection.Close();
		mConnectionActive = false;
	}
	mHandshakeComplete = false;
	mReceiveBuffer.clear();
}
