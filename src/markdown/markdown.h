#pragma once

#include <string>
#include <string_view>

namespace musings::markdown {
    class Markdown {
    public:
        struct Document {
            std::string content_html;
            std::string top_heading_text;
            std::string first_paragraph_text;
        };

    private:
        // tbd

    public:
        /// Parses a markdown document.
        ///
        /// @note This parser does not support frontmatter.
        /// Use `Frontmatter::split` first to separate
        /// the frontmatter from the markdown.
        std::string parse(std::string_view input);
    };
}