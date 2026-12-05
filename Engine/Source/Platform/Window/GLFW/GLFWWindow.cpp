#include "Platform/Window/GLFW/GLFWWindow.h"
#include "Core/Asserts.h"
#include "Core/Log/Log.h"
#include "Platform/Window/WindowSettings.h"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

LUMEN_DEFINE_LOG_CATEGORY_STATIC(LogGLFWWindow)

using namespace Lumen;

GLFWWindow::GLFWWindow(WindowId id, const WindowSettings& settings) : IWindow(id, settings)
{
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_POSITION_X, settings.xpos);
    glfwWindowHint(GLFW_POSITION_Y, settings.ypos);

    m_window = glfwCreateWindow(            //
        static_cast<int>(settings.width),   //
        static_cast<int>(settings.height),  //
        settings.title.c_str(),             //
        nullptr, nullptr);

    if (!m_window)
    {
        LUMEN_LOG(LogGLFWWindow, Error, "Failed to create GLFW window");
        return;
    }
}

GLFWWindow::~GLFWWindow()
{
    if (m_window)
    {
        glfwDestroyWindow(m_window);
        m_window = nullptr;
    }
}

bool GLFWWindow::isValid() const
{
    return m_window != nullptr;
}

bool GLFWWindow::closedRequested() const
{
    return m_window ? glfwWindowShouldClose(m_window) : true;
}
