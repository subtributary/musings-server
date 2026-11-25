#include "../../../src/http/headers/connection.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace musings::http::headers;

TEST(ConnectionHeaderTest, ClearResetsHeader) {
    {
        ConnectionHeader header;
        header.parse("close");
        header.clear();
        EXPECT_TRUE(header.empty());
        EXPECT_TRUE(header.valid());
    }
    {
        ConnectionHeader header;
        header.parse("invalid");
        header.clear();
        EXPECT_TRUE(header.empty());
        EXPECT_TRUE(header.valid());
    }
}

TEST(ConnectionHeaderTest, ParseWithClose) {
    ConnectionHeader header;
    header.parse("close");
    EXPECT_TRUE(header.valid());
    EXPECT_EQ(header, ConnectionHeader::Close);
}

TEST(ConnectionHeaderTest, ParseWithKeepAlive) {
    ConnectionHeader header;
    header.parse("keep-alive");
    EXPECT_TRUE(header.valid());
    EXPECT_EQ(header, ConnectionHeader::KeepAlive);
}

TEST(ConnectionHeaderTest, ParseWithInvalid) {
    ConnectionHeader header;
    header.parse("invalid");
    EXPECT_FALSE(header.valid());
}

TEST(ConnectionHeaderTest, WriteWithClose) {
    ConnectionHeader header;
    header = ConnectionHeader::Close;

    std::stringstream ss;
    header.write(ss);

    EXPECT_EQ(ss.str(), "Connection: close\r\n");
}

TEST(ConnectionHeaderTest, WriteWithKeepAlive) {
    ConnectionHeader header;
    header = ConnectionHeader::KeepAlive;

    std::stringstream ss;
    header.write(ss);

    EXPECT_EQ(ss.str(), "Connection: keep-alive\r\n");
}
