#pragma once
#include <string_view>

namespace musings::markdown {
    class Frontmatter {
    public:
        /// Splits a document into frontmatter and markdown.
        static std::pair<std::string_view, std::string_view> split(
            std::string_view input);
    };
}
