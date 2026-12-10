#pragma once

#include <string>
#include <string_view>

#include "document.h"

namespace musings::markdown {
    /// Parses a markdown document.
    ///
    /// @note This parser does not support frontmatter.
    /// Use `Frontmatter::split` first to separate
    /// the frontmatter from the markdown.
    Document parse_markdown(std::string_view input);
}
