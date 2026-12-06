#include "../../src/http/encoding.h"

#include <gtest/gtest.h>

using namespace musings::http;

TEST(EncodingTest, DecodesValue) {
    // Testing different casings of the encodings.
    auto unencoded = percent_decode("c%2b%2B");
    ASSERT_TRUE(unencoded.has_value());
    ASSERT_EQ(*unencoded, "c++");
}

TEST(EncodingTest, EncodesReservedChars) {
    auto encoded = percent_encode("Aaz", "a");
    ASSERT_EQ(encoded, "%41a%7a");
}

TEST(EncodingTest, EncodesUrl) {
    auto encoded = encode_url("/c++/about");
    ASSERT_EQ(encoded, "/c%2b%2b/about");
}

TEST(EncodingTest, EncodesUrlPart) {
    auto encoded = encode_url_part("/c++/about");
    ASSERT_EQ(encoded, "%2fc%2b%2b%2fabout");
}