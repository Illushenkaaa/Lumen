#pragma once

#include "Utility/ClassHelpers.h"
#include "Platform/Window/IWindowManager.h"

#include <expected>
#include <memory>

namespace Lumen
{

class GLFWWindowManager final : public IWindowManager, NonCopyable
{
public:
    GLFWWindowManager();
    ~GLFWWindowManager() override;

    void update() override;
    [[nodiscard]] bool areAllWindowsClosed() const override;
    [[nodiscard]] std::expected<WindowId, WindowManagerError> createWindow(const WindowSettings& settings) override;
    [[nodiscard]] std::shared_ptr<IWindow> getWindowById(WindowId id) const override;

private:
    void cleanupClosedWindows();
};

}  // namespace Lumen
