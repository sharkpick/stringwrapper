#include <gtest/gtest.h>

#include <stringwrapper.hpp>

namespace strings = stringwrapper;

TEST(TrimSpace, TrimsAllExpectedSpaceBytes)
{
    const auto input = " \r\n\t\v\fhello world!\r\n\t\v\f",
        want = "hello world!";
    ASSERT_EQ(want, strings::trim_space(input));
}

TEST(TrimSpace, DoesNotTrimUnexpectedMatchingBytes)
{
    const auto input = " \r\n\t\v\fhello \r\n\t\v\fworld \r\n\t\v\f",
        want = "hello \r\n\t\v\fworld";
    ASSERT_EQ(want, strings::trim_space(input));
}

TEST(Split, SplitsOnDelimiterProperly)
{
    const auto input = "hello: world";
    const auto want = std::vector<std::string>{"hello", "world"};
    ASSERT_EQ(want, strings::split(input, ": "));
}

TEST(Split, TrimsEntriesProperly)
{
    const auto input = "hello  world";
    const auto want = std::vector<std::string>{"hello", "", "world"};
    ASSERT_EQ(want, strings::split(input, " ", true));
}

TEST(Split, RemovesEmptyFieldsProperly)
{
    const auto input = "hello  world";
    const auto want = std::vector<std::string>{"hello", "world"};
    ASSERT_EQ(want, strings::split(input, " ", true, true));
}

int main(int argc, char* argv[])
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}