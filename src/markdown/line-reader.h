#pragma once
#include <string_view>

namespace musings::markdown {
    class LineReader {
        std::string_view input_;
        std::size_t pos_ = 0;

    public:
        explicit LineReader(std::string_view input)
            : input_(input)
        {}

        bool eof() const {
            return pos_ >= input_.size();
        }

        /// Start position of the next line to read.
        std::size_t pos() const {
            return pos_;
        }

        std::string_view read();
    };
}
