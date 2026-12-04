#include "ZappyWindow.hpp"

#include <iostream>


using namespace ultralight;

ZappyWindow::ZappyWindow()
{
	Settings settings;
	settings.file_system_path = "./gfx/web/dist/";
	Platform::instance().set_file_system(GetPlatformFileSystem("./gfx/web/dist/"));
	mApp = App::Create(settings);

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



void ZappyWindow::Run()
{
	mApp->Run();
}

void ZappyWindow::OnClose(Window *aWindow)
{
	(void)aWindow;
	mApp->Quit();
}

void ZappyWindow::OnResize(Window *aWindow, double aWidth, double aHeight)
{
	(void)aWindow;
	(void)aWidth;
	(void)aHeight;
}

void ZappyWindow::OnAddConsoleMessage(View *aCaller, const ConsoleMessage &aMsg)
{
	(void)aCaller;
	std::cout << "[JS] " << aMsg.message().utf8().data() << " (" << aMsg.source_id().utf8().data() << ":" << aMsg.line_number() << ")\n";
}
