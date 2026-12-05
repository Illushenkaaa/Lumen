#pragma once

#include "Utility/ForwardDeclarations.h"
#include "Core/Types.h"
#include "Utility/ClassHelpers.h"
#include "Platform/Window/WindowSettings.h"
#include "Platform/Window/WindowId.h"

#include <string>

namespace Lumen
{

class IWindow
{
public:
    explicit IWindow(WindowId id, const WindowSettings& settings) : m_Id(id)
    {
        setTitle(settings.title);
        setWidth(settings.width);
        setHeight(settings.height);
        setXpos(settings.xpos);
        setYpos(settings.ypos);
    }
    virtual ~IWindow() = default;

    [[nodiscard]] virtual bool isValid() const = 0;
    [[nodiscard]] virtual bool closedRequested() const = 0;

    [[nodiscard]] const WindowId& getId() const { return m_Id; }
    LUMEN_DECLARE_PROPERTY(std::string, Title)
    LUMEN_DECLARE_PROPERTY(uint32, Width)
    LUMEN_DECLARE_PROPERTY(uint32, Height)
    LUMEN_DECLARE_PROPERTY(int32, Xpos)
    LUMEN_DECLARE_PROPERTY(int32, Ypos)

protected:
    const WindowId m_Id;
};

}  // namespace Lumen
