#include "Runtime/Engine.h"
#include "Core/Log/Log.h"
#include "Platform/Window/WindowSettings.h"
#include "Platform/Window/IWindowManager.h"
#ifdef LUMEN_USE_GLFW
#include "Platform/Window/GLFW/GLFWWindowManager.h"
#endif

LUMEN_DEFINE_LOG_CATEGORY_STATIC(LogEngine)

using namespace Lumen;

Engine::Engine()
{
    LUMEN_LOG(LogEngine, Display, "Engine initialization...");

    // |===============================================================================================|
    // |                                             MANAGERS                                          |
    // |===============================================================================================|
    // /////////////////////////////////////////////////////
    //                  WINDOW MANAGER
#ifdef LUMEN_USE_GLFW
    m_windowManager = std::make_unique<GLFWWindowManager>();
    const auto windowResult = m_windowManager->createWindow(WindowSettings{});
    if (!windowResult)
    {
        LUMEN_LOG(LogEngine, Error, "Failed to create main window");
        return;
    }
    // /////////////////////////////////////////////////////

    m_initialized = true;
#else
    LUMEN_LOG(LogEngine, Fatal, "No window backend enabled. Enable LUMEN_USE_GLFW.");
#endif
}

Engine::~Engine()
{
    if (m_initialized)
    {
        LUMEN_LOG(LogEngine, Display, "Engine termination...");
    }
}

void Engine::run()
{
    while (!m_windowManager->areAllWindowsClosed())
    {
        m_windowManager->update();
    }
}
