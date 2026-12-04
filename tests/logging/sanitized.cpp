#include "../../src/logging/sanitized.h"

#include <gtest/gtest.h>

using namespace musings::logging;

TEST(SanitizedTest, FormatsSafeTextNormally) {
    std::string result = std::format("{}", Sanitized{"the quick red fox"});
    EXPECT_EQ(result, "the quick red fox");
}

TEST(SanitizedTest, EscapesTabsAndNewlines) {
    std::string result = std::format("{}", Sanitized{"\t\n\r"});
    EXPECT_EQ(result, "\\t\\n\\r");
}

TEST(SantizedTest, EscapesControlChars) {
    using namespace std::string_view_literals;
    std::string result = std::format("{}", Sanitized{"\0\x19\x7f"sv});
    EXPECT_EQ(result, "\\x00\\x19\\x7f");
}

TEST(SanitizedTest, EscapesHighValueChars) {
    std::string result = std::format("{}", Sanitized{"\x80\xff"});
    EXPECT_EQ(result, "\\x80\\xff");
}
