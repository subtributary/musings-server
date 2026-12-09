#include "frontmatter.h"

using namespace musings::markdown;

std::pair<std::string_view, std::string_view> Frontmatter::split(
    std::string_view input)
{
    std::size_t frontmatter_start;
    if (input.starts_with("---\r"))
        frontmatter_start = 4;
    else if (input.starts_with("---\r\n"))
        frontmatter_start = 5;
    else
        return {{}, input};

    std::size_t line_start = frontmatter_start;
    while (line_start <= input.size()) {
        std::size_t line_end = input.find('\n', line_start);

        // last line of input
        if (line_end == std::string_view::npos) {
            auto line = input.substr(line_start);
            if (line != "---" && line != "...")
                return {{}, input}; // No close? No frontmatter.
            return {input.substr(frontmatter_start, line_start), {}};
        }

        auto line = input.substr(line_start, line_end - line_start);
        if (!line.empty() && line.back() == '\r')
            line.remove_suffix(1);

        if (line == "---" || line == "...") {
            auto frontmatter = input.substr(frontmatter_start, line_start);
            auto markdown = input.substr(line_end + 1);
            return {frontmatter, markdown};
        }

        line_start = line_end + 1;
    }

    return {{}, input};
}
