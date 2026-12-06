#include "../../src/logging/entry.h"

#include <gtest/gtest.h>

using namespace musings::logging;

namespace {
    std::string read_line(std::stringstream& ss) {
        std::string line;
        std::getline(ss, line);
        return line;
    }

    void skip_timestamp(std::stringstream& ss) {
        std::string ignored;
        ss >> ignored >> ignored >> std::ws;
    }
}

TEST(EntryTest, WritesMessage) {
    std::stringstream ss;

    Entry(&ss, Category::Information, "test", "this is a test");

    skip_timestamp(ss);
    EXPECT_EQ(read_line(ss), "[INFO] [test] this is a test");
}

TEST(EntryTest, SanitizesMessage) {
    std::stringstream ss;

    Entry(&ss, Category::Information, "\tab", "escape\n");

    skip_timestamp(ss);
    EXPECT_EQ(read_line(ss), "[INFO] [\\tab] escape\\n");
}

TEST(EntryTest, WritesFields) {
    std::stringstream ss;

    Entry(&ss, Category::Information, "test", "this is a test")
        .field("property 1", "value 1")
        .field("property 2", "value 2");

    skip_timestamp(ss);
    EXPECT_EQ(read_line(ss), "[INFO] [test] this is a test");
    EXPECT_EQ(read_line(ss), "    - property 1: value 1");
    EXPECT_EQ(read_line(ss), "    - property 2: value 2");
}

TEST(EntryTest, SanitizesFields) {
    std::stringstream ss;

    Entry(&ss, Category::Information, "test", "this is a test")
        .field("\tab", "escape\n");

    skip_timestamp(ss);
    EXPECT_EQ(read_line(ss), "[INFO] [test] this is a test");
    EXPECT_EQ(read_line(ss), "    - \\tab: escape\\n");
}
