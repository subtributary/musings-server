#include "../../src/markdown/entities.h"

#include <gtest/gtest.h>

using namespace musings::markdown;

TEST(EntitiesTest, EmptyKey) {
    auto result = lookup_entity("");
    EXPECT_EQ(result, std::string_view{});
}

TEST(EntitiesTest, Found) {
    auto result = lookup_entity("&amp;");
    EXPECT_EQ(result, "&");
}

TEST(EntitiesTest, Uppercase) {
    auto result = lookup_entity("&AMP;");
    EXPECT_EQ(result, "&");
}

TEST(EntitiesTest, WrongKeyCasing) {
    auto result = lookup_entity("&Amp;");
    EXPECT_EQ(result, std::string_view{});
}

TEST(EntitiesTest, LongValue) {
    auto result = lookup_entity("&afr;");
    EXPECT_EQ(result, "\U0001d51e");
}

TEST(EntitiesTest, NotFound) {
    auto result = lookup_entity("&foobar;");
    EXPECT_EQ(result, std::string_view{});
}

TEST(EntitiesTest, NotFoundHighKey) {
    auto result = lookup_entity("&zzzz;");
    EXPECT_EQ(result, std::string_view{});
}
