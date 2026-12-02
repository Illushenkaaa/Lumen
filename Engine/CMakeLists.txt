# common options ->
project(LumenEngine VERSION 1.0.0)
configure_file(EngineConfig.h.template ${CMAKE_CURRENT_SOURCE_DIR}/Source/EngineConfig.h)

# target ->
file(GLOB_RECURSE LUMEN_SOURCES CONFIGURE_DEPENDS
	"${CMAKE_CURRENT_SOURCE_DIR}/Source/*.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/Source/*.h"
)

add_library(LumenEngine STATIC ${LUMEN_SOURCES})
target_include_directories(LumenEngine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/Source)
set_target_properties(LumenEngine PROPERTIES FOLDER "Engine")
setup_precompiled_headers(
    LumenEngine
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/LumenPch.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/LumenPch.cpp"
    "${LUMEN_SOURCES}"
)

if(MSVC)
	source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${LUMEN_SOURCES})
endif()