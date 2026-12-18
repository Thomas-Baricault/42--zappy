#pragma once

#include <deque>
#include <string>
#include <utility>

#include <AppCore/App.h>
#include <AppCore/Window.h>
#include <AppCore/Platform.h>
#include <Ultralight/platform/Platform.h>

#include "../Audio/AudioManager.hpp"
#include "../Network/TcpConnection.hpp"


using namespace ultralight;

class ZappyWindow : public AppListener, public WindowListener, public ViewListener
{
	private :
		RefPtr<App> mApp;
		RefPtr<Window> mWindow;
		RefPtr<Panel> mPanel;
		TcpConnection &mConnection;
		AudioManager mAudio;
		std::string mHostname;
		std::uint16_t mPort;
		bool mToClose;
		bool mConnectionActive;
		bool mHandshakeComplete;
		bool mWebReady;
		std::string mReceiveBuffer;
		std::deque<std::pair<std::string, std::string>> mWebEvents;

		void PollServer();
		void HandleMonitorCommand(const std::string &aMessage);
		void HandleAudioCommand(const std::string &aMessage);
		void SendToWeb(const std::string &aEvent, const std::string &aData);
		void FlushWebEvents();
		void CloseConnection();

	public :
		ZappyWindow(TcpConnection &aConnection, std::string aHostname, std::uint16_t aPort);
		~ZappyWindow() noexcept override;

		void Run();
		void Quit();
		void OnUpdate() override;
		void OnClose(Window *aWindow) override;
		void OnResize(Window *aWindow, double aWidth, double aHeight) override;
		void OnAddConsoleMessage(View *aCaller, const ConsoleMessage &aMsg) override;
};
