#include "../../src/markdown/markdown.h"

#include <gtest/gtest.h>

using namespace musings::markdown;

TEST(ParseMarkdownTest, Empty) {
    Document doc = parse_markdown("");
    EXPECT_EQ(doc.content_html, "<article></article>");
    EXPECT_TRUE(doc.summary.empty());
    EXPECT_TRUE(doc.title.empty());
}
