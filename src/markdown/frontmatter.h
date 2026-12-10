#pragma once
#include <string_view>

#include "document.h"

namespace musings::markdown {
    inline Document parse_frontmatter(std::string_view input) {
        return {}; // todo
    }

    /// Splits a document into frontmatter and markdown.
    std::pair<std::string_view, std::string_view> split_frontmatter(
        std::string_view input);
}
