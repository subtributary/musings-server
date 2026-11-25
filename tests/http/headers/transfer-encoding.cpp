#include "../../../src/http/headers/transfer-encoding.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace musings::http::headers;

TEST(TransferEncodingHeaderTest, ClearResetsHeader) {
    {
        TransferEncodingHeader header;
        header.parse("chunked");
        header.clear();
        EXPECT_TRUE(header.empty());
        EXPECT_TRUE(header.valid());
    }
    {
        TransferEncodingHeader header;
        header.parse("invalid");
        header.clear();
        EXPECT_TRUE(header.empty());
        EXPECT_TRUE(header.valid());
    }
}

TEST(TransferEncodingHeaderTest, ParseWithChunked) {
    TransferEncodingHeader header;
    header.parse("chunked");
    EXPECT_TRUE(header.valid());
    EXPECT_TRUE(header.chunked());
}

TEST(TransferEncodingHeaderTest, ParseWithChunkedUppercased) {
    TransferEncodingHeader header;
    header.parse("CHUNKED");
    EXPECT_TRUE(header.valid());
    EXPECT_TRUE(header.chunked());
}

TEST(TransferEncodingHeaderTest, ParseWithOther) {
    TransferEncodingHeader header;
    header.parse("other");
    EXPECT_FALSE(header.valid());
    EXPECT_FALSE(header.chunked());
}

TEST(TransferEncodingHeaderTest, ParseWithOtherThenChunked) {
    TransferEncodingHeader header;
    header.parse("other,chunked");
    EXPECT_TRUE(header.valid());
    EXPECT_TRUE(header.chunked());
}

TEST(TransferEncodingHeaderTest, ParseWithOtherThenChunkedSeparately) {
    TransferEncodingHeader header;
    header.parse("other");
    header.parse("chunked");
    EXPECT_TRUE(header.valid());
    EXPECT_TRUE(header.chunked());
}