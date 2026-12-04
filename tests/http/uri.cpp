#include "../../src/http/uri.h"

#include <gtest/gtest.h>

using namespace musings::http;

// Note:
// Some of these tests use URIs that are invalid for HTTP, such as "?q=1";
// but they are treated as valid by the URI parser.

TEST(UriTest, Wildcard) {
    auto uri = Uri::parse("*");
    ASSERT_TRUE(uri.has_value());
    ASSERT_EQ(uri->path(), "*");
}

TEST(UriTest, PathOnly) {
    auto uri = Uri::parse("/path/to/resource");
    ASSERT_TRUE(uri.has_value());
    ASSERT_EQ(uri->path(), "/path/to/resource");
}

TEST(UriTest, EncodedPath) {
    // Testing different casings of the encodings.
    auto uri = Uri::parse("/c%2b%2B");
    ASSERT_TRUE(uri.has_value());
    ASSERT_EQ(uri->path(), "/c++");
}

// We are following RFC 3986 here: a plus is a plus and "%20" is a space.
// Some other standards and conventions have different opinions on the matter.
// If those apply at higher levels, the plus can be substituted there.
TEST(UriTest, PathWithPlus) {
    auto uri = Uri::parse("a+b");
    ASSERT_TRUE(uri.has_value());
    ASSERT_EQ(uri->path(), "a+b");
}

TEST(UriTest, QueryOnly) {
    auto uri = Uri::parse("?q=1");
    ASSERT_TRUE(uri.has_value());
    ASSERT_EQ(uri->path(), "");
    ASSERT_EQ(uri->query("q"), "1");
}

TEST(UriTest, EncodedQuery) {
    // Testing different casings of the encodings.
    auto uri = Uri::parse("?lang=c%2b%2B");
    ASSERT_TRUE(uri.has_value());
    ASSERT_EQ(uri->path(), "");
    ASSERT_EQ(uri->query("lang"), "c++");
}

TEST(UriTest, MultipleQueries) {
    auto uri = Uri::parse("?a=1&b=2");
    ASSERT_TRUE(uri.has_value());
    ASSERT_EQ(uri->path(), "");
    ASSERT_EQ(uri->query("a"), "1");
    ASSERT_EQ(uri->query("b"), "2");
}

TEST(UriTest, NoQueryValue) {
    auto uri = Uri::parse("?a=");
    ASSERT_TRUE(uri.has_value());
    ASSERT_EQ(uri->path(), "");
    ASSERT_EQ(uri->query("a"), "");
}

TEST(UriTest, EmptyQuery) {
    auto uri = Uri::parse("?");
    ASSERT_TRUE(uri.has_value());
    ASSERT_EQ(uri->path(), "");
    ASSERT_EQ(uri->query(""), "");
}

TEST(UriTest, DuplicateQuery) {
    auto uri = Uri::parse("?q=1&q=2");
    ASSERT_TRUE(uri.has_value());
    ASSERT_EQ(uri->path(), "");
    ASSERT_EQ(uri->query("q"), "2");
}

TEST(UriTest, PathAndQuery) {
    auto uri = Uri::parse("/path?q=2");
    ASSERT_TRUE(uri.has_value());
    ASSERT_EQ(uri->path(), "/path");
    ASSERT_EQ(uri->query("q"), "2");
}

TEST(UriTest, FragmentOnly) {
    auto uri = Uri::parse("#hashtag");
    ASSERT_TRUE(uri.has_value());
    ASSERT_EQ(uri->path(), "");
    ASSERT_EQ(uri->query(""), "");
}

TEST(UriTest, PathAndQueryAndFragment) {
    auto uri = Uri::parse("/path?q=2#hashtag&q=4");
    ASSERT_TRUE(uri.has_value());
    ASSERT_EQ(uri->path(), "/path");
    ASSERT_EQ(uri->query("q"), "2");
}

TEST(UriTest, ToString) {
    auto uri = Uri::parse("/path?q=2");
    ASSERT_TRUE(uri.has_value());
    ASSERT_EQ(uri->to_string(), "/path?q=2");
}
