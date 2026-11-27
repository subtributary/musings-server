#include "../../../src/http/headers/allow.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace musings::http::headers;

TEST(AllowHeaderTest, WriteWhenEmpty) {
    AllowHeader header;

    std::stringstream ss;
    header.write(ss);

    EXPECT_EQ(ss.str(), "Allow: \r\n");
}

TEST(AllowHeaderTest, WriteWithGet) {
    AllowHeader header;
    header.add(AllowHeader::Get);

    std::stringstream ss;
    header.write(ss);

    EXPECT_EQ(ss.str(), "Allow: GET\r\n");
}

TEST(AllowHeaderTest, WriteWithMultiple) {
    AllowHeader header;
    header.add(AllowHeader::Get);
    header.add(AllowHeader::Head);
    header.add(AllowHeader::Options);

    std::stringstream ss;
    header.write(ss);

    EXPECT_EQ(ss.str(), "Allow: GET, HEAD, OPTIONS\r\n");
}

TEST(AllowHeaderTest, WriteWithDuplicates) {
    AllowHeader header;
    header.add(AllowHeader::Get);
    header.add(AllowHeader::Get);

    std::stringstream ss;
    header.write(ss);

    EXPECT_EQ(ss.str(), "Allow: GET\r\n");
}