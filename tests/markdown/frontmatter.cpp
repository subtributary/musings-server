#include "../../src/markdown/frontmatter.h"

#include <gtest/gtest.h>

using namespace musings::markdown;

TEST(SplitFrontmatterTest, Empty) {
    auto [fm, md] = split_frontmatter("");
    EXPECT_EQ(fm, "");
    EXPECT_EQ(md, "");
}

TEST(SplitFrontmatterTest, MarkdownOnly) {
    auto [fm, md] = split_frontmatter("Hello");
    EXPECT_EQ(fm, "");
    EXPECT_EQ(md, "Hello");
}

TEST(SplitFrontmatterTest, FrontmatterOnly) {
    auto [fm, md] = split_frontmatter("---\nfm\n---");
    EXPECT_EQ(fm, "fm");
    EXPECT_EQ(md, "");
}

TEST(SplitFrontmatterTest, AlternateFrontmatterEnding) {
    auto [fm, md] = split_frontmatter("---\nfm\n...");
    EXPECT_EQ(fm, "fm");
    EXPECT_EQ(md, "");
}

TEST(SplitFrontmatterTest, FrontmatterAndEmptyMarkdown) {
    auto [fm, md] = split_frontmatter("---\nfm\n---\n");
    EXPECT_EQ(fm, "fm");
    EXPECT_EQ(md, "");
}

TEST(SplitFrontmatterTest, UnterminatedFrontmatter) {
    auto [fm, md] = split_frontmatter("---\nfm\n");
    EXPECT_EQ(fm, "");
    EXPECT_EQ(md, "---\nfm\n");
}

TEST(SplitFrontmatterTest, FrontmatterAndMarkdown) {
    auto [fm, md] = split_frontmatter("---\nfm\n---\nmd");
    EXPECT_EQ(fm, "fm");
    EXPECT_EQ(md, "md");
}

TEST(SplitFrontmatterTest, FrontmatterAndMarkdownCrLf) {
    auto [fm, md] = split_frontmatter("---\r\nfm\r\n---\r\nmd");
    EXPECT_EQ(fm, "fm");
    EXPECT_EQ(md, "md");
}


