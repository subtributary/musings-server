#pragma once
#include "frontmatter.h"
#include "markdown.h"
#include "url-transformer.h"

namespace musings::markdown {
    struct ParsedDocument {
        std::string html;
        std::string title;
        std::string summary;
    };

    class Parser {
        MarkdownParser markdown_parser_;

    public:
        explicit Parser(const UrlTransformer& url_transformer)
            : markdown_parser_(url_transformer)
        {}

        /// Join the data from Markdown and frontmatter into one struct.
        /// In case of conflicts, the frontmatter data takes priority.
        ParsedDocument join(
            ParsedMarkdown markdown,
            ParsedFrontmatter frontmatter) const;

        /// Parse a Markdown document that may have frontmatter.
        ParsedDocument parse(std::string_view input) const;
    };
}
