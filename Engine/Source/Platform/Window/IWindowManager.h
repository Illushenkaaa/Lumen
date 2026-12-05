#pragma once

#include "Utility/ForwardDeclarations.h"
#include "Core/Types.h"
#include "Platform/Window/WindowId.h"

#include <expected>
#include <memory>
#include <unordered_map>

namespace Lumen
{

enum class WindowManagerError : uint8
{
    ManagerIsNotInitialized,
    WindowCreationFailed
};

class IWindowManager
{
public:
    virtual ~IWindowManager() = default;

    virtual void update() = 0;
    [[nodiscard]] virtual bool areAllWindowsClosed() const = 0;
    [[nodiscard]] virtual std::expected<WindowId, WindowManagerError> createWindow(const WindowSettings& settings) = 0;
    [[nodiscard]] virtual std::shared_ptr<IWindow> getWindowById(WindowId id) const = 0;

protected:
    bool m_initialized{false};
    WindowId m_nextWindowId{0};
    std::unordered_map<WindowId, std::shared_ptr<IWindow>> m_windows;
};

}  // namespace Lumen
