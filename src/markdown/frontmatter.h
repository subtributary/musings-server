#pragma once
#include <string>
#include <string_view>

namespace musings::markdown {
    struct ParsedFrontmatter {
        std::string title;
        std::string summary;
    };

    ParsedFrontmatter parse_frontmatter(
        std::string_view input);

    /// Splits a document into frontmatter and Markdown.
    std::pair<std::string_view, std::string_view> split_frontmatter(
        std::string_view input);
}
