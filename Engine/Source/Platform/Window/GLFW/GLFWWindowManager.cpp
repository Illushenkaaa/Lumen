#include "Platform/Window/GLFW/GLFWWindowManager.h"
#include "Platform/Window/GLFW/GLFWWindow.h"
#include "Core/Asserts.h"
#include "Core/Log/Log.h"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

LUMEN_DEFINE_LOG_CATEGORY_STATIC(LogGLFWWindowManager)

using namespace Lumen;

GLFWWindowManager::GLFWWindowManager()
{
    // set error callback ->
    glfwSetErrorCallback(                                                                         //
        [](int errorCode, const char* description)                                                //
        {                                                                                         //
            LUMEN_LOG(LogGLFWWindowManager, Error, "GLFW error {}: {}", errorCode, description);  //
        });

    // init GLFW ->
    if (!glfwInit())
    {
        LUMEN_LOG(LogGLFWWindowManager, Error, "Failed to initialize GLFW");
        glfwSetErrorCallback(nullptr);
        return;
    }

    m_initialized = true;
    LUMEN_LOG(LogGLFWWindowManager, Display, "GLFWWindowManager initialized");
}

GLFWWindowManager::~GLFWWindowManager()
{
    // cleanup all windows & terminate GLFW ->
    m_windows.clear();
    if (m_initialized)
    {
        glfwSetErrorCallback(nullptr);
        glfwTerminate();
    }

    m_initialized = false;
    LUMEN_LOG(LogGLFWWindowManager, Display, "GLFWWindowManager terminated");
}

void GLFWWindowManager::update()
{
    LUMEN_ASSERT_DEBUG(m_initialized, "GLFWWindowManager must be initialized before update()");

    glfwPollEvents();
    cleanupClosedWindows();
}

bool GLFWWindowManager::areAllWindowsClosed() const
{
    return m_windows.empty();
}

std::expected<WindowId, WindowManagerError> GLFWWindowManager::createWindow(const WindowSettings& settings)
{
    if (!m_initialized)
    {
        LUMEN_LOG(LogGLFWWindowManager, Error, "Cannot create window. GLFWWindowManager should be initialized");
        return std::unexpected(WindowManagerError::ManagerIsNotInitialized);
    }

    const WindowId currentWindowId = m_nextWindowId++;

    auto window = std::make_shared<GLFWWindow>(currentWindowId, settings);
    if (!window->isValid())
    {
        LUMEN_LOG(LogGLFWWindowManager, Error, "Failed to create a window");
        return std::unexpected(WindowManagerError::WindowCreationFailed);
    }
    m_windows[currentWindowId] = window;

    LUMEN_LOG(LogGLFWWindowManager, Display, "Added window with id={}", currentWindowId.value);

    return currentWindowId;
}

std::shared_ptr<IWindow> GLFWWindowManager::getWindowById(WindowId id) const
{
    const auto it = m_windows.find(id);
    return it != m_windows.end() ? it->second : nullptr;
}

void GLFWWindowManager::cleanupClosedWindows()
{
    for (auto it = m_windows.begin(); it != m_windows.end();)
    {
        if (it->second->closedRequested())
        {
            LUMEN_LOG(LogGLFWWindowManager, Display, "Removed closed window with id: {}", it->first.value);
            it = m_windows.erase(it);
            continue;
        }
        ++it;
    }
}
