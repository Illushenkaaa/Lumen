#pragma once

#include "Utility/ForwardDeclarations.h"
#include "Utility/ClassHelpers.h"

#include <memory>

namespace Lumen
{

class Engine final : NonCopyable, NonMovable
{
public:
    Engine();
    ~Engine();

    void run();

private:
    std::unique_ptr<IWindowManager> m_windowManager;
    bool m_initialized{false};
};

}  // namespace Lumen
