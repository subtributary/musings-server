#include "line-reader.h"

using namespace musings::markdown;

std::string_view LineReader::read() {
    std::size_t line_start = pos_;
    std::size_t line_end = pos_ = input_.find('\n', pos_);

    if (line_end == std::string_view::npos) {
        line_end = pos_ = input_.size();
        return input_.substr(line_start);
    }

    // Consume newline.
    ++pos_;

    std::size_t line_length = line_end - line_start;
    std::string_view line = input_.substr(line_start, line_length);
    if (line.ends_with('\r'))
        line.remove_suffix(1);

    return line;
}
