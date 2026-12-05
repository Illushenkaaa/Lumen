# common options ->
project(LumenEngine VERSION 1.0.0)
configure_file(EngineConfig.h.template ${CMAKE_CURRENT_SOURCE_DIR}/Source/Runtime/EngineConfig.h)

# target ->
file(GLOB_RECURSE LUMEN_ENGINE_SOURCES CONFIGURE_DEPENDS
	"${CMAKE_CURRENT_SOURCE_DIR}/Source/*.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/Source/*.h"
)

add_library(LumenEngine STATIC ${LUMEN_ENGINE_SOURCES})
target_include_directories(LumenEngine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/Source)
set_target_properties(LumenEngine PROPERTIES FOLDER "Engine")
setup_precompiled_headers(
    LumenEngine
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/LumenPch.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/LumenPch.cpp"
    "${LUMEN_ENGINE_SOURCES}"
)

# add libs ->
find_package(spdlog CONFIG REQUIRED)
target_link_libraries(LumenEngine PRIVATE spdlog::spdlog)

if(LUMEN_USE_GLFW)
	find_package(glfw3 CONFIG REQUIRED)
	target_link_libraries(LumenEngine PRIVATE glfw)
	target_compile_definitions(LumenEngine PRIVATE LUMEN_USE_GLFW)
endif()

if(MSVC)
	source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${LUMEN_ENGINE_SOURCES})
endif()

# tests ->
set(LUMEN_ENGINE_TEST_RUNNER_SOURCES
	Tests/AssertTests.cpp
	Tests/LogTests.cpp
	Tests/WindowTests.cpp
)

add_executable(LumenEngineTestRunner ${LUMEN_ENGINE_TEST_RUNNER_SOURCES})
find_package(GTest CONFIG REQUIRED)
target_link_libraries(LumenEngineTestRunner PRIVATE LumenEngine gtest::gtest)
set_target_properties(LumenEngineTestRunner PROPERTIES FOLDER "Engine")
