#include "Core/Log/Log.h"

#include <gtest/gtest.h>
#include <string>

using namespace Lumen;

TEST(Log, ValidVerbosityLevel)
{
    EXPECT_TRUE(ValidVerbosityLevel<LogVerbosity::NoLogging>);
    EXPECT_TRUE(ValidVerbosityLevel<LogVerbosity::Fatal>);
    EXPECT_FALSE(ValidVerbosityLevel<static_cast<LogVerbosity>(255)>);
}

TEST(Log, ValidLogCategory)
{
    EXPECT_TRUE(ValidLogCategory<LogCategory>);
    EXPECT_TRUE(ValidLogCategory<const LogCategory&>);
    EXPECT_TRUE(ValidLogCategory<std::string>);
    EXPECT_FALSE(ValidLogCategory<int>);
}
