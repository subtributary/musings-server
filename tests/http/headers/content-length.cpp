#include "../../../src/http/headers/content-length.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace musings::http::headers;

TEST(ContentLengthHeaderTest, ClearResetsHeader) {
    {
        ContentLengthHeader header;
        header.parse("0");
        header.clear();
        EXPECT_TRUE(header.empty());
        EXPECT_TRUE(header.valid());
    }
    {
        ContentLengthHeader header;
        header.parse("invalid");
        header.clear();
        EXPECT_TRUE(header.empty());
        EXPECT_TRUE(header.valid());
    }
}

TEST(ContentLengthHeaderTest, ParseWithSingleValue) {
    ContentLengthHeader header;
    header.parse("1");
    EXPECT_TRUE(header.valid());
    EXPECT_EQ(header.value(), 1);
}

TEST(ContentLengthHeaderTest, ParseWithMultipleSameValues) {
    ContentLengthHeader header;
    header.parse("1,1");
    EXPECT_TRUE(header.valid());
    EXPECT_EQ(header.value(), 1);
}

TEST(ContentLengthHeaderTest, ParseWithMultipleDifferentValues) {
    ContentLengthHeader header;
    header.parse("1,2");
    EXPECT_FALSE(header.valid());
}

TEST(ContentLengthHeaderTest, ParseTwiceWithSameValue) {
    ContentLengthHeader header;
    header.parse("1");
    header.parse("1");
    EXPECT_TRUE(header.valid());
    EXPECT_EQ(header.value(), 1);
}

TEST(ContentLengthHeaderTest, ParseTwiceWithDifferentValues) {
    ContentLengthHeader header;
    header.parse("1");
    header.parse("2");
    EXPECT_FALSE(header.valid());
}

TEST(ContentLengthHeaderTest, ParseWithNegativeValue) {
    ContentLengthHeader header;
    header.parse("-1");
    EXPECT_FALSE(header.valid());
}

TEST(ContentLengthHeaderTest, ParseWithDecimalValue) {
    ContentLengthHeader header;
    header.parse("3.14");
    EXPECT_FALSE(header.valid());
}

TEST(ContentLengthHeaderTest, Write) {
    ContentLengthHeader header;
    header = 1;

    std::stringstream ss;
    header.write(ss);

    EXPECT_EQ(ss.str(), "Content-Length: 1\r\n");
}