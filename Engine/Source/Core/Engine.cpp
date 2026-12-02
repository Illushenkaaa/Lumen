#include "Core/Engine.h"

using namespace Lumen;

Engine::Engine()
{
    std::cout << "Engine initialized!" << std::endl;
    m_initialized = true;
}

Engine::~Engine()
{
    std::cout << "Engine terminated!" << std::endl;
    m_initialized = false;
}

void Engine::run()
{
    while (true)
    {
    }
}
