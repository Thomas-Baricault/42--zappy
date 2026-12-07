#include "ZappyWindow.hpp"

#include <iostream>
#include <csignal>
#include <cstdio>
#include <cstdlib>


using namespace ultralight;

static volatile std::sig_atomic_t gSigintReceived = 0;
static void handleSigint(int)
{
    gSigintReceived = 1;
}

ZappyWindow::ZappyWindow()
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
    // if (mApp)
    //     mApp->set_listener(nullptr);
    // if (mPanel)
    // {
    //     mPanel->view()->set_view_listener(nullptr);
    //     mPanel = nullptr;
    // }
    // if (mWindow)
    // {
    //     mWindow->set_listener(nullptr);
    //     mWindow = nullptr;
    // }
    // mApp = nullptr;
	if (mApp)
        mApp->set_listener(nullptr);
    if (mWindow)
        mWindow->set_listener(nullptr);
    if (mPanel)
        mPanel->view()->set_view_listener(nullptr);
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
if (gSigintReceived)
    {
        gSigintReceived = 0;
        // On termine immédiatement et proprement sans déclencher le bug de teardown GLX/X11 sur SIGINT
        std::fflush(stdout);
        std::_Exit(0);
    }
}

void ZappyWindow::OnClose(Window *aWindow)
{
	(void)aWindow;
    // if (mPanel && mPanel->view())
    //     mPanel->view()->set_view_listener(nullptr);
    // if (mWindow)
    //     mWindow->set_listener(nullptr);
    // mApp->Quit();
	Quit();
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
