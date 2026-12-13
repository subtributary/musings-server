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

        /// Parse a Markdown document that may have frontmatter.
        ///
        /// If a property is defined by both frontmatter and Markdown,
        /// the frontmatter value is used.
        ParsedDocument parse(std::string_view input) const;
    };
}
