#include "../../src/markdown/frontmatter.h"

#include <gtest/gtest.h>

using namespace musings::markdown;

TEST(FrontmatterSplitTest, Empty) {
    auto [fm, md] = Frontmatter::split("");
    ASSERT_EQ(fm, "");
    ASSERT_EQ(md, "");
}

TEST(FrontmatterSplitTest, MarkdownOnly) {
    auto [fm, md] = Frontmatter::split("Hello");
    ASSERT_EQ(fm, "");
    ASSERT_EQ(md, "Hello");
}

TEST(FrontmatterSplitTest, FrontmatterOnly) {
    auto [fm, md] = Frontmatter::split("---\nfm\n---");
    ASSERT_EQ(fm, "fm");
    ASSERT_EQ(md, "");
}

TEST(FrontmatterSplitTest, AlternateFrontmatterEnding) {
    auto [fm, md] = Frontmatter::split("---\nfm\n...");
    ASSERT_EQ(fm, "fm");
    ASSERT_EQ(md, "");
}

TEST(FrontmatterSplitTest, FrontmatterAndEmptyMarkdown) {
    auto [fm, md] = Frontmatter::split("---\nfm\n---\n");
    ASSERT_EQ(fm, "fm");
    ASSERT_EQ(md, "");
}

TEST(FrontmatterSplitTest, UnterminatedFrontmatter) {
    auto [fm, md] = Frontmatter::split("---\nfm\n");
    ASSERT_EQ(fm, "");
    ASSERT_EQ(md, "---\nfm\n");
}

TEST(FrontmatterSplitTest, FrontmatterAndMarkdown) {
    auto [fm, md] = Frontmatter::split("---\nfm\n---\nmd");
    ASSERT_EQ(fm, "fm");
    ASSERT_EQ(md, "md");
}


