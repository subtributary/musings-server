#include "frontmatter.h"

namespace {
    struct LineReader {
        std::string_view input;
        std::size_t pos = 0;
        std::size_t line_start, line_end;

        bool eof() const {
            return pos >= input.size();
        }

        std::string_view read() {
            line_start = pos;
            line_end = pos = input.find('\n', pos);
            if (pos == std::string_view::npos) {
                line_end = pos = input.size();
                return input.substr(line_start);
            }

            ++pos; // consume newline.

            std::size_t line_length = line_end - line_start;
            std::string_view line = input.substr(line_start, line_length);
            if (line.ends_with('\r')) {
                --line_end;
                line.remove_suffix(1);
            }

            return line;
        }
    };
}

std::pair<std::string_view, std::string_view>
musings::markdown::split_frontmatter(std::string_view input) {
    LineReader reader{ .input = input };
    if (reader.read() != "---")
        return {{}, input};

    std::size_t fm_start = reader.pos;
    std::size_t fm_end = fm_start;
    while (!reader.eof()) {
        auto line = reader.read();
        if (line == "---" || line == "...") {
            auto frontmatter = input.substr(fm_start, fm_end - fm_start);
            auto content = input.substr(reader.pos);
            return {frontmatter, content};
        }
        fm_end = reader.line_end;
    }

    return {{}, input};
}
