#include "../../src/markdown/markdown.h"

#include <gtest/gtest.h>

using namespace musings::markdown;
using namespace std::string_view_literals;

TEST(ParseMarkdownTest, Empty) {
    auto [content_html, title, summary] = parse_markdown("");
    EXPECT_EQ(content_html, "<article></article>");
    EXPECT_TRUE(title.empty());
    EXPECT_TRUE(summary.empty());
}

TEST(ParseMarkdownTest, Title) {
    auto doc = parse_markdown("# apples");
    EXPECT_EQ(doc.title, "apples");
    EXPECT_EQ(doc.html, "<article></article>");
}

TEST(ParseMarkdownTest, TitleNeedingEscaped) {
    auto doc = parse_markdown("# apples & bananas");
    EXPECT_EQ(doc.title, "apples & bananas");
    EXPECT_EQ(doc.html, "<article></article>");
}

TEST(ParseMarkdownTest, TitleWithEntity) {
    auto doc = parse_markdown("# apples &amp; bananas");
    EXPECT_EQ(doc.title, "apples & bananas");
    EXPECT_EQ(doc.html, "<article></article>");
}

TEST(ParseMarkdownTest, TitleWithFormatting) {
    auto doc = parse_markdown("# *apples*");
    EXPECT_EQ(doc.title, "apples");
    EXPECT_EQ(doc.html, "<article></article>");
}

TEST(ParseMarkdownTest, TitleWithHtml) {
    auto doc = parse_markdown("# <p>title</p>");
    EXPECT_EQ(doc.title, "<p>title</p>");
    EXPECT_EQ(doc.html, "<article></article>");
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

TEST(ParseMarkdownTest, Admonition) {
    auto doc = parse_markdown("> [!TIP]\n> hello");
    EXPECT_EQ(doc.html,
        "<article>"
        "<div class='admonition admonition-tip'><p>hello</p></div>"
        "</article>");
}

TEST(ParseMarkdownTest, InvalidAdmonition) {
    auto doc = parse_markdown("> ![INVALID]\n> hello");
    EXPECT_EQ(doc.html,
        "<article>"
        "<blockquote><p>![INVALID] hello</p></blockquote>"
        "</article>");
}

TEST(ParseMarkdownTest, CodeBlock) {
    auto doc = parse_markdown("```\nhello\n```");
    EXPECT_EQ(doc.html,
        "<article>"
        "<pre><code>hello\n</code></pre>"
        "</article>");
}

TEST(ParseMarkdownTest, CodeBlockWithLanguage) {
    auto doc = parse_markdown("```c++\nhello\n```");
    EXPECT_EQ(doc.html,
        "<article>"
        "<pre><code class='language-c++'>hello\n</code></pre>"
        "</article>");
}

TEST(ParseMarkdownTest, CodeBlockWithNull) {
    auto doc = parse_markdown("```null\0\nhello\0\n```"sv);

    // md4c duplicates null characters in code blocks.
    // Its `md_text_with_null_replacement` function doesn't consume the NUL,
    // so it gets sent once (correctly) as null then again as text.
    // This is what the value should be:
    EXPECT_NE(doc.html,
        "<article>"
        "<pre><code class='language-null\ufffd'>hello\ufffd\n</code></pre>"
        "</article>");

    // Since we can't easily have that, do a regression test:
    EXPECT_EQ(doc.html,
        "<article>"
        "<pre><code class='language-null\ufffd'>hello\ufffd\ufffd\n</code></pre>"
        "</article>");
}

TEST(ParseMarkdownTest, CodeBlockWithQuotes) {
    auto doc = parse_markdown("```\"c'\n\"hi'\n```");
    EXPECT_EQ(doc.html,
        "<article>"
        "<pre><code class='language-&quot;c&#39;'>&quot;hi&#39;\n</code></pre>"
        "</article>");
}

TEST(ParseMarkdownTest, Footnotes) {
    auto doc = parse_markdown(
        "hello[^label]\n\n"
        "goodbye[^label]\n\n"
        "[^label]: footnote");
    EXPECT_EQ(doc.html,
        "<article>"
        "<p>hello<sup><a class='footnote-reference' href='#footnote-1' id='footnote-reference-1-1'>1</a></sup></p>"
        "<p>goodbye<sup><a class='footnote-reference' href='#footnote-1' id='footnote-reference-1-2'>1</a></sup></p>"
        "<section class='footnotes'><ol><li class='footnote' id='footnote-1'>footnote</li></ol></section>"
        "</article>");
}

TEST(ParseMarkdownTest, TopHeading) {
    auto doc = parse_markdown("# title");
    EXPECT_EQ(doc.html, "<article></article>");
    EXPECT_EQ(doc.title, "title");
}

TEST(ParseMarkdownTest, TopHeadingAfterParagraph) {
    auto doc = parse_markdown("hello\n\n# title");
    EXPECT_EQ(doc.html, "<article><p>hello</p><h1>title</h1></article>");
    EXPECT_EQ(doc.title, "");
}

TEST(ParseMarkdownTest, OrderedList) {
    auto doc = parse_markdown("1. apple\n2. banana");
    EXPECT_EQ(doc.html, "<article><ol start='1'><li>apple</li><li>banana</li></ol></article>");
}

TEST(ParseMarkdownTest, OrderedListWithStart) {
    auto doc = parse_markdown("2. apple\n3. banana");
    EXPECT_EQ(doc.html, "<article><ol start='2'><li>apple</li><li>banana</li></ol></article>");
}

TEST(ParseMarkdownTest, Paragraphs) {
    auto doc = parse_markdown("hello\nbonjour\n\nhello again");
    EXPECT_EQ(doc.html, "<article><p>hello bonjour</p><p>hello again</p></article>");
    EXPECT_EQ(doc.summary, "hello bonjour");
}

TEST(ParseMarkdownTest, DirectBlockMappings) {
    {
        auto doc = parse_markdown("---");
        EXPECT_EQ(doc.html, "<article><hr></article>");
    }
    {
        auto doc = parse_markdown("> hello");
        EXPECT_EQ(doc.html, "<article><blockquote><p>hello</p></blockquote></article>");
    }
    {
        auto doc = parse_markdown("* apple\n* banana");
        EXPECT_EQ(doc.html, "<article><ul><li>apple</li><li>banana</li></ul></article>");
    }
}

/* Parsing inline formatting */

TEST(ParseMarkdownTest, Link) {
    auto doc = parse_markdown("[text](https://example.com)");
    EXPECT_EQ(doc.html,
        "<article><p>"
        "<a href='https://example.com'>text</a>"
        "</p></article>");
}

TEST(ParseMarkdownTest, LinkWithTitle) {
    auto doc = parse_markdown("[text](https://example.com \"title\")");
    EXPECT_EQ(doc.html,
        "<article><p>"
        "<a href='https://example.com' title='title'>text</a>"
        "</p></article>");
}

TEST(ParseMarkdownTest, LinkWithEntity) {
    auto doc = parse_markdown("[&amp;text](https://example.com/&amp; \"&amp;title\")"sv);
    EXPECT_EQ(doc.html,
        "<article><p>"
        "<a href='https://example.com/&amp;' title='&amp;title'>&amp;text</a>"
        "</p></article>");
}

TEST(ParseMarkdownTest, LinkWithNull) {
    auto doc = parse_markdown("[text\0](https://example.com/\0 \"title\0\")"sv);

    // Destinations with a null character cannot be parsed by md4c.
    // This is what the value should be:
    EXPECT_NE(doc.html,
        "<article><p>"
        "<a href='https://example.com/\ufffd' title='title\ufffd'>text\ufffd</a>"
        "</p></article>");

    // Since we can't easily have that, do a regression test:
    EXPECT_EQ(doc.html,
        "<article><p>"
        "[text\ufffd](https://example.com/\ufffd &quot;title\ufffd&quot;)"
        "</p></article>");
}

TEST(ParseMarkdownTest, Image) {
    auto doc = parse_markdown("![alt](https://example.com)");
    EXPECT_EQ(doc.html,
        "<article><p>"
        "<img src='https://example.com' alt='alt'>"
        "</p></article>");
}

TEST(ParseMarkdownTest, ImageWithTitle) {
    auto doc = parse_markdown("![alt](https://example.com \"title\")");
    EXPECT_EQ(doc.html,
        "<article><p>"
        "<img src='https://example.com' alt='alt' title='title'>"
        "</p></article>");
}

TEST(ParseMarkdownTest, ImageWithEntity) {
    auto doc = parse_markdown("![&amp;](https://example.com/&amp; \"a&amp;b\")");
    EXPECT_EQ(doc.html,
        "<article><p>"
        "<img src='https://example.com/&amp;' alt='&amp;' title='a&amp;b'>"
        "</p></article>");
}

TEST(ParseMarkdownTest, ImageWithNull) {
    auto doc = parse_markdown("![alt\0](https://example.com/\0 \"title\0\")"sv);

    // Destinations with a null character cannot be parsed by md4c.
    // This is what the value should be:
    EXPECT_NE(doc.html,
        "<article><p>"
        "<img src='https://example.com/\ufffd' alt='alt\ufffd' title='title\ufffd'>"
        "</p></article>");

    // Since we can't easily have that, do a regression test:
    EXPECT_EQ(doc.html,
        "<article><p>"
        "![alt\ufffd](https://example.com/\ufffd &quot;title\ufffd&quot;)"
        "</p></article>");
}

TEST(ParseMarkdownTest, ImageWithFormattedAlt) {
    auto doc = parse_markdown("![*alt*](https://example.com)");
    EXPECT_EQ(doc.html,
        "<article><p>"
        "<img src='https://example.com' alt='alt'>"
        "</p></article>");
}

TEST(ParseMarkdownTest, ImageWithinImage) {
    auto doc = parse_markdown("![one ![two](inner) three](outer)");
    EXPECT_EQ(doc.html,
        "<article><p>"
        "<img src='outer' alt='one two three'>"
        "</p></article>");
}

TEST(ParseMarkdownTest, DirectSpanMappings) {
    {
        auto doc = parse_markdown("`code`");
        EXPECT_EQ(doc.html, "<article><p><code>code</code></p></article>");
    }
    {
        auto doc = parse_markdown("~~text~~");
        EXPECT_EQ(doc.html, "<article><p><del>text</del></p></article>");
    }
    {
        auto doc = parse_markdown("*text*");
        EXPECT_EQ(doc.html, "<article><p><em>text</em></p></article>");
    }
    {
        auto doc = parse_markdown("++text++");
        EXPECT_EQ(doc.html, "<article><p><ins>text</ins></p></article>");
    }
    {
        auto doc = parse_markdown("==text==");
        EXPECT_EQ(doc.html, "<article><p><mark>text</mark></p></article>");
    }
    {
        auto doc = parse_markdown("**text**");
        EXPECT_EQ(doc.html, "<article><p><strong>text</strong></p></article>");
    }
}

/* Parsing text */

TEST(ParseMarkdownTest, Breaks) {
    auto doc = parse_markdown("hello\nworld\n\nbonjour\neveryone");
    EXPECT_EQ(doc.summary, "hello world");
    EXPECT_EQ(doc.html, "<article><p>hello world</p><p>bonjour everyone</p></article>");
}

TEST(ParseMarkdownTest, SingleAmpersand) {
    auto doc = parse_markdown("apples & bananas");
    EXPECT_EQ(doc.summary, "apples & bananas");
    EXPECT_EQ(doc.html, "<article><p>apples & bananas</p></article>");
}

TEST(ParseMarkdownTest, TextWithNullChar) {
    auto doc = parse_markdown("null\0"sv);
    EXPECT_EQ(doc.summary, "null\ufffd");
    EXPECT_EQ(doc.html, "<article><p>null\ufffd</p></article>");
}

TEST(ParseMarkdownTest, TextWithEntity) {
    auto doc = parse_markdown("apples &amp; bananas");
    EXPECT_EQ(doc.summary, "apples & bananas");
    EXPECT_EQ(doc.html, "<article><p>apples &amp; bananas</p></article>");
}

TEST(ParseMarkdownTest, TextWithNumericEntity) {
    auto doc = parse_markdown("&#65;bc");
    EXPECT_EQ(doc.summary, "Abc");
    EXPECT_EQ(doc.html, "<article><p>&#65;bc</p></article>");
}

TEST(ParseMarkdownTest, TextWithHexEntity) {
    auto doc = parse_markdown("&#x41;bc");
    EXPECT_EQ(doc.summary, "Abc");
    EXPECT_EQ(doc.html, "<article><p>&#x41;bc</p></article>");
}

TEST(ParseMarkdownTest, TextWithInvalidEntity) {
    auto doc = parse_markdown("apples &zzzz; bananas");
    EXPECT_EQ(doc.summary, "apples &zzzz; bananas");
    EXPECT_EQ(doc.html, "<article><p>apples &zzzz; bananas</p></article>");
}

TEST(ParseMarkdownTest, TextWithHtml) {
    auto doc = parse_markdown("<p>text</p>");
    EXPECT_EQ(doc.summary, "<p>text</p>");
    EXPECT_EQ(doc.html, "<article><p>&lt;p&gt;text&lt;/p&gt;</p></article>");
}
