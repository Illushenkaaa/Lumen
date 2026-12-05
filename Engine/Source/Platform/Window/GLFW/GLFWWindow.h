#pragma once

#include "Utility/ForwardDeclarations.h"
#include "Utility/ClassHelpers.h"
#include "Platform/Window/IWindow.h"

namespace Lumen
{

class GLFWWindow final : public IWindow, NonCopyable, NonMovable
{
public:
    explicit GLFWWindow(WindowId id, const WindowSettings& settings);
    ~GLFWWindow() override;

    [[nodiscard]] bool isValid() const override;
    [[nodiscard]] bool closedRequested() const override;

private:
    GLFWwindow* m_window{nullptr};
};

}  // namespace Lumen
