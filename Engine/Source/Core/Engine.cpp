#include "Core/Engine.h"

#include "Log/Log.h"

LUMEN_DEFINE_LOG_CATEGORY_STATIC(LogEngine)

using namespace Lumen;

Engine::Engine()
{
    LUMEN_LOG(LogEngine, Display, "Engine initialized!");
    m_initialized = true;
}

Engine::~Engine()
{
    LUMEN_LOG(LogEngine, Display, "Engine terminated!");
    m_initialized = false;
}

void Engine::run()
{
    while (true)
    {
    }
}
