#pragma once

#include <AppCore/App.h>
#include <AppCore/Window.h>
#include <AppCore/Platform.h>
#include <Ultralight/platform/Platform.h>


using namespace ultralight;

class ZappyWindow : public AppListener, public WindowListener, public ViewListener
{
	private :
		RefPtr<App> mApp;
		RefPtr<Window> mWindow;
		RefPtr<Panel> mPanel;
		bool mToClose;

	public :
		ZappyWindow();
		~ZappyWindow() noexcept override;

		void Run();
		void Quit();
		void OnUpdate() override;
		void OnClose(Window *aWindow) override;
		void OnResize(Window *aWindow, double aWidth, double aHeight) override;
		void OnAddConsoleMessage(View *aCaller, const ConsoleMessage &aMsg) override;
};
