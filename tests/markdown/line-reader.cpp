#include "../../src/markdown/line-reader.h"

#include <gtest/gtest.h>

using namespace musings::markdown;

TEST(LineReaderTest, Empty) {
    LineReader reader("");
    EXPECT_EQ(reader.pos(), 0);
    EXPECT_TRUE(reader.eof());

    std::string_view line = reader.read();
    EXPECT_TRUE(line.empty());
    EXPECT_EQ(reader.pos(), 0);
    EXPECT_TRUE(reader.eof());
}

TEST(LineReaderTest, SingleLine) {
    std::string_view input = "single line";
    LineReader reader(input);
    EXPECT_EQ(reader.pos(), 0);
    EXPECT_FALSE(reader.eof());

    std::string_view line = reader.read();
    EXPECT_EQ(line, "single line");
    EXPECT_EQ(line.data(), input.data());
    EXPECT_EQ(line.length(), input.length());
    EXPECT_EQ(reader.pos(), input.length());
    EXPECT_TRUE(reader.eof());
}

TEST(LineReaderTest, MultiLine) {
    std::string_view input = "line one\nline two";
    LineReader reader(input);
    EXPECT_EQ(reader.pos(), 0);
    EXPECT_FALSE(reader.eof());

    std::string_view line1 = reader.read();
    EXPECT_EQ(line1, "line one");
    EXPECT_EQ(line1.data(), input.data());
    EXPECT_FALSE(reader.eof());

    std::string_view line2 = reader.read();
    EXPECT_EQ(line2, "line two");
    EXPECT_EQ(line2.data(), input.data() + line1.length() + 1);
    EXPECT_EQ(reader.pos(), input.length());
    EXPECT_TRUE(reader.eof());
}

TEST(LineReaderTest, MultiLineCrLf) {
    std::string_view input = "line one\r\nline two";
    LineReader reader(input);
    EXPECT_EQ(reader.pos(), 0);
    EXPECT_FALSE(reader.eof());

    std::string_view line1 = reader.read();
    EXPECT_EQ(line1, "line one");
    EXPECT_EQ(line1.data(), input.data());
    EXPECT_FALSE(reader.eof());

    std::string_view line2 = reader.read();
    EXPECT_EQ(line2, "line two");
    EXPECT_EQ(line2.data(), input.data() + line1.length() + 2);
    EXPECT_EQ(reader.pos(), input.length());
    EXPECT_TRUE(reader.eof());
}