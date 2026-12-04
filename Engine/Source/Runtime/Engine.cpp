#include "Runtime/Engine.h"

#include "Core/Assert.h"
#include "Log/Log.h"

LUMEN_DEFINE_LOG_CATEGORY_STATIC(LogEngine)

using namespace Lumen;

Engine::Engine()
{
    LUMEN_LOG(LogEngine, Display, "Engine initialized");
    m_initialized = true;
}

Engine::~Engine()
{
    LUMEN_LOG(LogEngine, Display, "Engine terminated");
    m_initialized = false;
}

void Engine::run()
{
    LUMEN_ASSERT(m_initialized, "Engine must be initialized before run()");

    while (true)
    {
    }
}
