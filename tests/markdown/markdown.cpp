#include "../../src/markdown/markdown.h"

#include <gtest/gtest.h>

using namespace musings::markdown;
using namespace std::string_view_literals;

namespace {
    struct MockUrlTransform : UrlTransformer {
        /// Last input seen by `process`.
        mutable std::string seen_input;

        /// If empty, `process` is an identity function.
        /// If nonempty, `process` returns this value.
        std::string forced_output;

        std::string process(std::string_view input) const override {
            this->seen_input = input;
            if (!forced_output.empty())
                return forced_output;
            return std::string(input);
        }
    };

    /// Helper function to succinctly parse Markdown without url transforms.
    ParsedMarkdown parse_markdown(std::string_view input) {
        MockUrlTransform url_transform;
        return MarkdownParser(url_transform).parse(input);
    }
}

TEST(MarkdownParserTest, Empty) {
    auto [content_html, title, summary] = parse_markdown("");
    EXPECT_EQ(content_html, "<article></article>");
    EXPECT_TRUE(title.empty());
    EXPECT_TRUE(summary.empty());
}

TEST(MarkdownParserTest, Title) {
    auto doc = parse_markdown("# apples");
    EXPECT_EQ(doc.title, "apples");
    EXPECT_EQ(doc.html, "<article></article>");
}

TEST(MarkdownParserTest, TitleNeedingEscaped) {
    auto doc = parse_markdown("# apples & bananas");
    EXPECT_EQ(doc.title, "apples & bananas");
    EXPECT_EQ(doc.html, "<article></article>");
}

TEST(MarkdownParserTest, TitleWithEntity) {
    auto doc = parse_markdown("# apples &amp; bananas");
    EXPECT_EQ(doc.title, "apples & bananas");
    EXPECT_EQ(doc.html, "<article></article>");
}

TEST(MarkdownParserTest, TitleWithFormatting) {
    auto doc = parse_markdown("# *apples*");
    EXPECT_EQ(doc.title, "apples");
    EXPECT_EQ(doc.html, "<article></article>");
}

TEST(MarkdownParserTest, TitleWithHtml) {
    auto doc = parse_markdown("# <p>title</p>");
    EXPECT_EQ(doc.title, "<p>title</p>");
    EXPECT_EQ(doc.html, "<article></article>");
}

// Further title testing is in heading tests.

TEST(MarkdownParserTest, Summary) {
    auto doc = parse_markdown("apples");
    EXPECT_EQ(doc.summary, "apples");
}

TEST(MarkdownParserTest, SummaryNeedingEscaped) {
    auto doc = parse_markdown("apples & bananas");
    EXPECT_EQ(doc.summary, "apples & bananas");
}

TEST(MarkdownParserTest, SummaryWithEntity) {
    auto doc = parse_markdown("apples &amp; bananas");
    EXPECT_EQ(doc.summary, "apples & bananas");
}

TEST(MarkdownParserTest, SummaryWithHtml) {
    auto doc = parse_markdown("<p>title</p>");
    EXPECT_EQ(doc.summary, "<p>title</p>");
}

// Further summary testing is in paragraph tests.

/* Parsing blocks */

TEST(MarkdownParserTest, Admonition) {
    auto doc = parse_markdown("> [!TIP]\n> hello");
    EXPECT_EQ(doc.html,
        "<article>"
        "<div class='admonition admonition-tip'><p>hello</p></div>"
        "</article>");
}

TEST(MarkdownParserTest, InvalidAdmonition) {
    auto doc = parse_markdown("> ![INVALID]\n> hello");
    EXPECT_EQ(doc.html,
        "<article>"
        "<blockquote><p>![INVALID] hello</p></blockquote>"
        "</article>");
}

TEST(MarkdownParserTest, CodeBlock) {
    auto doc = parse_markdown("```\nhello\n```");
    EXPECT_EQ(doc.html,
        "<article>"
        "<pre><code>hello\n</code></pre>"
        "</article>");
}

TEST(MarkdownParserTest, CodeBlockWithLanguage) {
    auto doc = parse_markdown("```c++\nhello\n```");
    EXPECT_EQ(doc.html,
        "<article>"
        "<pre><code class='language-c++'>hello\n</code></pre>"
        "</article>");
}

TEST(MarkdownParserTest, CodeBlockWithNull) {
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

TEST(MarkdownParserTest, CodeBlockWithQuotes) {
    auto doc = parse_markdown("```\"c'\n\"hi'\n```");
    EXPECT_EQ(doc.html,
        "<article>"
        "<pre><code class='language-&quot;c&#39;'>&quot;hi&#39;\n</code></pre>"
        "</article>");
}

TEST(MarkdownParserTest, Footnotes) {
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

TEST(MarkdownParserTest, TopHeading) {
    auto doc = parse_markdown("# title");
    EXPECT_EQ(doc.html, "<article></article>");
    EXPECT_EQ(doc.title, "title");
}

TEST(MarkdownParserTest, TopHeadingAfterParagraph) {
    auto doc = parse_markdown("hello\n\n# title");
    EXPECT_EQ(doc.html, "<article><p>hello</p><h1>title</h1></article>");
    EXPECT_EQ(doc.title, "");
}

TEST(MarkdownParserTest, OrderedList) {
    auto doc = parse_markdown("1. apple\n2. banana");
    EXPECT_EQ(doc.html, "<article><ol start='1'><li>apple</li><li>banana</li></ol></article>");
}

TEST(MarkdownParserTest, OrderedListWithStart) {
    auto doc = parse_markdown("2. apple\n3. banana");
    EXPECT_EQ(doc.html, "<article><ol start='2'><li>apple</li><li>banana</li></ol></article>");
}

TEST(MarkdownParserTest, Paragraphs) {
    auto doc = parse_markdown("hello\nbonjour\n\nhello again");
    EXPECT_EQ(doc.html, "<article><p>hello bonjour</p><p>hello again</p></article>");
    EXPECT_EQ(doc.summary, "hello bonjour");
}

TEST(MarkdownParserTest, DirectBlockMappings) {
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

TEST(MarkdownParserTest, Link) {
    MockUrlTransform sentinel;
    auto doc = MarkdownParser(sentinel).parse("[text](https://example.com)");
    EXPECT_EQ(sentinel.seen_input, "https://example.com");
    EXPECT_EQ(doc.html,
        "<article><p>"
        "<a href='https://example.com'>text</a>"
        "</p></article>");
}

TEST(MarkdownParserTest, LinkWithTitle) {
    MockUrlTransform sentinel;
    auto doc = MarkdownParser(sentinel).parse(
        "[text](https://example.com \"title\")");
    EXPECT_EQ(sentinel.seen_input, "https://example.com");
    EXPECT_EQ(doc.html,
        "<article><p>"
        "<a href='https://example.com' title='title'>text</a>"
        "</p></article>");
}

TEST(MarkdownParserTest, LinkWithEntity) {
    MockUrlTransform sentinel;
    auto doc = MarkdownParser(sentinel).parse(
        "[&amp;text](https://example.com/&amp; \"&amp;title\")"sv);
    EXPECT_EQ(sentinel.seen_input, "https://example.com/&amp;");
    EXPECT_EQ(doc.html,
        "<article><p>"
        "<a href='https://example.com/&amp;' title='&amp;title'>&amp;text</a>"
        "</p></article>");
}

TEST(MarkdownParserTest, LinkWithNull) {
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

TEST(MarkdownParserTest, Image) {
    MockUrlTransform sentinel;
    auto doc = MarkdownParser(sentinel).parse("![alt](https://example.com)");
    EXPECT_EQ(sentinel.seen_input, "https://example.com");
    EXPECT_EQ(doc.html,
        "<article><p>"
        "<img src='https://example.com' alt='alt'>"
        "</p></article>");
}

TEST(MarkdownParserTest, ImageWithTitle) {
    MockUrlTransform sentinel;
    auto doc = MarkdownParser(sentinel).parse(
        "![alt](https://example.com \"title\")");
    EXPECT_EQ(sentinel.seen_input, "https://example.com");
    EXPECT_EQ(doc.html,
        "<article><p>"
        "<img src='https://example.com' alt='alt' title='title'>"
        "</p></article>");
}

TEST(MarkdownParserTest, ImageWithEntity) {
    MockUrlTransform sentinel;
    auto doc = MarkdownParser(sentinel).parse(
        "![&amp;](https://example.com/&amp; \"a&amp;b\")");
    EXPECT_EQ(sentinel.seen_input, "https://example.com/&amp;");
    EXPECT_EQ(doc.html,
        "<article><p>"
        "<img src='https://example.com/&amp;' alt='&amp;' title='a&amp;b'>"
        "</p></article>");
}

TEST(MarkdownParserTest, ImageWithNull) {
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

TEST(MarkdownParserTest, ImageWithFormattedAlt) {
    auto doc = parse_markdown("![*alt*](https://example.com)");
    EXPECT_EQ(doc.html,
        "<article><p>"
        "<img src='https://example.com' alt='alt'>"
        "</p></article>");
}

TEST(MarkdownParserTest, ImageWithinImage) {
    auto doc = parse_markdown("![one ![two](inner) three](outer)");
    EXPECT_EQ(doc.html,
        "<article><p>"
        "<img src='outer' alt='one two three'>"
        "</p></article>");
}

TEST(MarkdownParserTest, DirectSpanMappings) {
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

TEST(MarkdownParserTest, Breaks) {
    auto doc = parse_markdown("hello\nworld\n\nbonjour\neveryone");
    EXPECT_EQ(doc.summary, "hello world");
    EXPECT_EQ(doc.html, "<article><p>hello world</p><p>bonjour everyone</p></article>");
}

TEST(MarkdownParserTest, SingleAmpersand) {
    auto doc = parse_markdown("apples & bananas");
    EXPECT_EQ(doc.summary, "apples & bananas");
    EXPECT_EQ(doc.html, "<article><p>apples & bananas</p></article>");
}

TEST(MarkdownParserTest, TextWithNullChar) {
    auto doc = parse_markdown("null\0"sv);
    EXPECT_EQ(doc.summary, "null\ufffd");
    EXPECT_EQ(doc.html, "<article><p>null\ufffd</p></article>");
}

TEST(MarkdownParserTest, TextWithEntity) {
    auto doc = parse_markdown("apples &amp; bananas");
    EXPECT_EQ(doc.summary, "apples & bananas");
    EXPECT_EQ(doc.html, "<article><p>apples &amp; bananas</p></article>");
}

TEST(MarkdownParserTest, TextWithNumericEntity) {
    auto doc = parse_markdown("&#65;bc");
    EXPECT_EQ(doc.summary, "Abc");
    EXPECT_EQ(doc.html, "<article><p>&#65;bc</p></article>");
}

TEST(MarkdownParserTest, TextWithHexEntity) {
    auto doc = parse_markdown("&#x41;bc");
    EXPECT_EQ(doc.summary, "Abc");
    EXPECT_EQ(doc.html, "<article><p>&#x41;bc</p></article>");
}

TEST(MarkdownParserTest, TextWithInvalidEntity) {
    auto doc = parse_markdown("apples &zzzz; bananas");
    EXPECT_EQ(doc.summary, "apples &zzzz; bananas");
    EXPECT_EQ(doc.html, "<article><p>apples &zzzz; bananas</p></article>");
}

TEST(MarkdownParserTest, TextWithHtml) {
    auto doc = parse_markdown("<p>text</p>");
    EXPECT_EQ(doc.summary, "<p>text</p>");
    EXPECT_EQ(doc.html, "<article><p>&lt;p&gt;text&lt;/p&gt;</p></article>");
}
