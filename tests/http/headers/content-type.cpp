#include "../../../src/http/headers/content-type.h"

#include <gtest/gtest.h>

using namespace musings::http::headers;

TEST(ContentTypeHeaderTest, IncludesNoSniffOption) {
    ContentTypeHeader header;
    header = "example/example";

    std::stringstream ss;
    header.write(ss);

    EXPECT_EQ(ss.str(),
        "Content-Type: example/example\r\n"
        "X-Content-Type-Options: nosniff\r\n");
}