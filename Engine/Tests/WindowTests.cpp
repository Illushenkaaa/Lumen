#include "Platform/Window/WindowId.h"

#include <gtest/gtest.h>

using namespace Lumen;

TEST(Window, WindowIdComaprisonShouldWorkCorrectly)
{
    const WindowId first{42};
    const WindowId second{42};

    EXPECT_EQ(first, second);
}

TEST(Window, WindowIdIncrementShouldWorkCorrectly)
{
    WindowId id{42};
    const WindowId previous = id++;

    EXPECT_EQ(previous.value, 42);
    EXPECT_EQ(id.value, 43);
}
