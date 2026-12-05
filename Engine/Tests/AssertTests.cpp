#include "Core/Asserts.h"

#include <gtest/gtest.h>

TEST(Assert, BreaksOnFalseCondition)
{
    EXPECT_DEATH(LUMEN_ASSERT(false, "Expected break"), "");

#ifndef NDEBUG
    EXPECT_DEATH(LUMEN_ASSERT_DEBUG(false, "Expected break"), "");
#else
    (void(0));
#endif
}
