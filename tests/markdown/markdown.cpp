#include "../../src/markdown/markdown.h"

#include <gtest/gtest.h>

using namespace musings::markdown;

TEST(ParseMarkdownTest, Empty) {
    auto [content_html, title, summary] = parse_markdown("");
    EXPECT_EQ(content_html, "<article></article>");
    EXPECT_TRUE(title.empty());
    EXPECT_TRUE(summary.empty());
}

TEST(ParseMarkdownTest, Title) {
    auto doc = parse_markdown("# apples");
    EXPECT_EQ(doc.title, "apples");
}

TEST(ParseMarkdownTest, TitleNeedingEscaped) {
    auto doc = parse_markdown("# apples & bananas");
    EXPECT_EQ(doc.title, "apples & bananas");
}

TEST(ParseMarkdownTest, TitleWithEntity) {
    auto doc = parse_markdown("# apples &amp; bananas");
    EXPECT_EQ(doc.title, "apples & bananas");
}

TEST(ParseMarkdownTest, TitleWithFormatting) {
    auto doc = parse_markdown("# *apples*");
    EXPECT_EQ(doc.title, "apples");
}

TEST(ParseMarkdownTest, TitleWithHtml) {
    auto doc = parse_markdown("# <p>title</p>");
    EXPECT_EQ(doc.title, "<p>title</p>");
}

// Further title testing is in heading tests.

TEST(ParseMarkdownTest, Summary) {
    auto doc = parse_markdown("apples");
    EXPECT_EQ(doc.summary, "apples");
}

TEST(ParseMarkdownTest, SummaryNeedingEscaped) {
    auto doc = parse_markdown("apples & bananas");
    EXPECT_EQ(doc.summary, "apples & bananas");
}

TEST(ParseMarkdownTest, SummaryWithEntity) {
    auto doc = parse_markdown("apples &amp; bananas");
    EXPECT_EQ(doc.summary, "apples & bananas");
}

TEST(ParseMarkdownTest, SummaryWithHtml) {
    auto doc = parse_markdown("<p>title</p>");
    EXPECT_EQ(doc.summary, "<p>title</p>");
}

// Further summary testing is in paragraph tests.

/* Parsing blocks */

TEST(ParseMarkdownTest, AdmonitionBlock) {
    auto doc = parse_markdown("> [!TIP]\n> hello");
    EXPECT_EQ(doc.content_html,
        "<article>"
        "<div class='admonition admonition-tip'><p>hello</p></div>"
        "</article>");
}

TEST(ParseMarkdownTest, InvalidAdmonitionBlock) {
    auto doc = parse_markdown("> ![INVALID]\n> hello");
    EXPECT_EQ(doc.content_html,
        "<article>"
        "<blockquote><p>![INVALID] hello</p></blockquote>"
        "</article>");
}

TEST(ParseMarkdownTest, CodeBlock) {
    auto doc = parse_markdown("```\nhello\n```");
    EXPECT_EQ(doc.content_html,
        "<article>"
        "<pre><code>hello\n</code></pre>"
        "</article>");
}

TEST(ParseMarkdownTest, CodeBlockWithLanguage) {
    auto doc = parse_markdown("```c++\nhello\n```");
    EXPECT_EQ(doc.content_html,
        "<article>"
        "<pre><code class='language-c++'>hello\n</code></pre>"
        "</article>");
}

TEST(ParseMarkdownTest, Footnote) {
    auto doc = parse_markdown("hello[^label]\n\n[^label]: footnote");
    EXPECT_EQ(doc.content_html,
        "<article>"
        "<p>hello<sup><a class='footnote-reference' href='#footnote-1' id='footnote-reference-1'>1</a></sup></p>"
        "<section class='footnotes'><ol><li class='footnote' id='footnote-1'>footnote</li></ol></section>"
        "</article>");
}

TEST(ParseMarkdownTest, TopHeading) {
    auto doc = parse_markdown("# title");
    EXPECT_EQ(doc.content_html, "<article></article>");
    EXPECT_EQ(doc.title, "title");
}

TEST(ParseMarkdownTest, TopHeadingAfterParagraph) {
    auto doc = parse_markdown("hello\n\n# title");
    EXPECT_EQ(doc.content_html, "<article><p>hello</p><h1>title</h1></article>");
    EXPECT_EQ(doc.title, "");
}

TEST(ParseMarkdownTest, OrderedList) {
    auto doc = parse_markdown("1. apple\n2. banana");
    EXPECT_EQ(doc.content_html, "<article><ol start='1'><li>apple</li><li>banana</li></ol></article>");
}

TEST(ParseMarkdownTest, OrderedListWithStart) {
    auto doc = parse_markdown("2. apple\n3. banana");
    EXPECT_EQ(doc.content_html, "<article><ol start='2'><li>apple</li><li>banana</li></ol></article>");
}

TEST(ParseMarkdownTest, Paragraphs) {
    auto doc = parse_markdown("hello\nbonjour\n\nhello again");
    EXPECT_EQ(doc.content_html, "<article><p>hello bonjour</p><p>hello again</p></article>");
    EXPECT_EQ(doc.summary, "hello bonjour");
}

TEST(ParseMarkdownTest, DirectBlockMappings) {
    {
        auto doc = parse_markdown("---");
        EXPECT_EQ(doc.content_html, "<article><hr></article>");
    }
    {
        auto doc = parse_markdown("> hello");
        EXPECT_EQ(doc.content_html, "<article><blockquote><p>hello</p></blockquote></article>");
    }
    {
        auto doc = parse_markdown("* apple\n* banana");
        EXPECT_EQ(doc.content_html, "<article><ul><li>apple</li><li>banana</li></ul></article>");
    }
}

/* Parsing inline formatting */

TEST(ParseMarkdownTest, Link) {
    auto doc = parse_markdown("[text](https://example.com)");
    EXPECT_EQ(doc.content_html, "<article><p><a href='https://example.com'>text</a></p></article>");
}

TEST(ParseMarkdownTest, LinkWithTitle) {
    auto doc = parse_markdown("[text](https://example.com \"title\")");
    EXPECT_EQ(doc.content_html, "<article><p><a href='https://example.com' title='title'>text</a></p></article>");
}

TEST(ParseMarkdownTest, Image) {
    auto doc = parse_markdown("![alt](https://example.com)");
    EXPECT_EQ(doc.content_html, "<article><p><img src='https://example.com' alt='alt'></p></article>");
}

TEST(ParseMarkdownTest, ImageWithTitle) {
    auto doc = parse_markdown("![alt](https://example.com \"title\")");
    EXPECT_EQ(doc.content_html, "<article><p><img src='https://example.com' alt='alt' title='title'></p></article>");
}

TEST(ParseMarkdownTest, ImageWithFormatting) {
    auto doc = parse_markdown("![*alt*](https://example.com)");
    EXPECT_EQ(doc.content_html, "<article><p><img src='https://example.com' alt='alt'></p></article>");
}

TEST(ParseMarkdownTest, DirectSpanMappings) {
    {
        auto doc = parse_markdown("`code`");
        EXPECT_EQ(doc.content_html, "<article><p><code>code</code></p></article>");
    }
    {
        auto doc = parse_markdown("~~text~~");
        EXPECT_EQ(doc.content_html, "<article><p><del>text</del></p></article>");
    }
    {
        auto doc = parse_markdown("*text*");
        EXPECT_EQ(doc.content_html, "<article><p><em>text</em></p></article>");
    }
    {
        auto doc = parse_markdown("++text++");
        EXPECT_EQ(doc.content_html, "<article><p><ins>text</ins></p></article>");
    }
    {
        auto doc = parse_markdown("==text==");
        EXPECT_EQ(doc.content_html, "<article><p><mark>text</mark></p></article>");
    }
    {
        auto doc = parse_markdown("**text**");
        EXPECT_EQ(doc.content_html, "<article><p><strong>text</strong></p></article>");
    }
}

/* Parsing text */

TEST(ParseMarkdownTest, Breaks) {
    auto doc = parse_markdown("hello\nworld\n\nbonjour\neveryone");
    EXPECT_EQ(doc.content_html, "<article><p>hello world</p><p>bonjour everyone</p></article>");
    EXPECT_EQ(doc.summary, "hello world");
}

TEST(ParseMarkdownTest, TextNeedingEscaped) {
    auto doc = parse_markdown("apples & bananas");
    EXPECT_EQ(doc.content_html, "<article><p>apples &amp; bananas</p></article>");
    EXPECT_EQ(doc.summary, "apples & bananas");
}

TEST(ParseMarkdownTest, TextWithNullChar) {
    using namespace std::string_view_literals;
    auto doc = parse_markdown("null\0"sv);
    EXPECT_EQ(doc.content_html, "<article><p>null\ufffd</p></article>");
    EXPECT_EQ(doc.summary, "null\ufffd");
}

TEST(ParseMarkdownTest, TextWithEntity) {
    auto doc = parse_markdown("apples &amp; bananas");
    EXPECT_EQ(doc.content_html, "<article><p>apples &amp; bananas</p></article>");
    EXPECT_EQ(doc.summary, "apples & bananas");
}

TEST(ParseMarkdownTest, TextWithHtml) {
    auto doc = parse_markdown("<p>text</p>");
    EXPECT_EQ(doc.content_html, "<article><p>&lt;p&gt;text&lt;/p&gt;</p></article>");
    EXPECT_EQ(doc.summary, "<p>text</p>");
}
