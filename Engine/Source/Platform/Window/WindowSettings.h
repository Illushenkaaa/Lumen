#pragma once

#include "Core/Types.h"

#include <string>

namespace Lumen
{

struct WindowSettings final
{
    std::string title{"Main window"};
    uint32 width{1280};
    uint32 height{720};
    int32 xpos{50};
    int32 ypos{50};
};

}  // namespace Lumen
