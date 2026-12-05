#pragma once

#include "Core/Log/Log.h"

LUMEN_DEFINE_LOG_CATEGORY_STATIC(LogAssert)

// Can be used in Debug/Release mode
#define LUMEN_ASSERT(expr, message)                                                            \
    do                                                                                         \
    {                                                                                          \
        if (!(expr))                                                                           \
        {                                                                                      \
            LUMEN_LOG_VERBOSE(LogAssert, Fatal, "Assertion failed: {}. {}", #expr, (message)); \
        }                                                                                      \
    } while (0)

// Only for Debug mode
#ifndef NDEBUG
#define LUMEN_ASSERT_DEBUG(expr, message) LUMEN_ASSERT(expr, message)
#else
#define LUMEN_ASSERT_DEBUG(expr, message) ((void)0)
#endif