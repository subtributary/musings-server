#include "../../src/markdown/frontmatter.h"

#include <gtest/gtest.h>

using namespace musings::markdown;

TEST(ParseFrontmatterTest, Empty) {
    auto result = parse_frontmatter("");
    EXPECT_TRUE(result.title.empty());
    EXPECT_TRUE(result.summary.empty());
}

TEST(ParseFrontmatterTest, UnknownProperty) {
    auto result = parse_frontmatter("unknown: applesauce");
    EXPECT_TRUE(result.title.empty());
    EXPECT_TRUE(result.summary.empty());
}

TEST(ParseFrontmatterTest, SingleLine) {
    auto result = parse_frontmatter("title: Hello");
    EXPECT_EQ(result.title, "Hello");
}

TEST(ParseFrontmatterTest, EndingNewline) {
    auto result = parse_frontmatter("title: Hello\n");
    EXPECT_EQ(result.title, "Hello");
}

TEST(ParseFrontmatterTest, Lf) {
    auto result = parse_frontmatter(
        "title: Hello\n"
        "summary: It is a typical English greeting.");
    EXPECT_EQ(result.title, "Hello");
    EXPECT_EQ(result.summary, "It is a typical English greeting.");
}

TEST(ParseFrontmatterTest, CrLf) {
    auto result = parse_frontmatter(
        "title: Hello\r\n"
        "summary: It is a typical English greeting.");
    EXPECT_EQ(result.title, "Hello");
    EXPECT_EQ(result.summary, "It is a typical English greeting.");
}

// If the document continues after the frontmatter ends.
TEST(ParseFrontmatterTest, UnterminatedString) {
    std::string input = "\ntitle: Hello";
    std::string_view frontmatter{input.data(), 1};
    auto result = parse_frontmatter(frontmatter);
    EXPECT_NE(result.title, "Hello");
}

TEST(ParseFrontmatterTest, Title) {
    auto result = parse_frontmatter("title: Hello");
    EXPECT_EQ(result.title, "Hello");
}

TEST(ParseFrontmatterTest, Summary) {
    auto result = parse_frontmatter("summary: Hello");
    EXPECT_EQ(result.summary, "Hello");
}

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


