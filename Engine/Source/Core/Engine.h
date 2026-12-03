#pragma once

#include "Core/Utility.h"

namespace Lumen
{

class Engine final : NonCopyable, NonMovable
{
public:
    Engine();
    ~Engine();

    void run();

private:
    bool m_initialized{false};
};

}  // namespace Lumen