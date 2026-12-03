#include "Log/Log.h"
#include <gtest/gtest.h>

using namespace Lumen;

TEST(LogConcepts, ValidVerbosityLevel)
{
    EXPECT_TRUE(ValidVerbosityLevel<LogVerbosity::NoLogging>);
    EXPECT_TRUE(ValidVerbosityLevel<LogVerbosity::Fatal>);
    EXPECT_FALSE(ValidVerbosityLevel<static_cast<LogVerbosity>(255)>);
}

TEST(LogConcepts, ValidLogCategory)
{
    EXPECT_TRUE(ValidLogCategory<LogCategory>);
    EXPECT_TRUE(ValidLogCategory<const LogCategory&>);
    EXPECT_TRUE(ValidLogCategory<std::string>);
    EXPECT_FALSE(ValidLogCategory<int>);
}
