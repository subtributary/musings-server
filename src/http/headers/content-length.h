#pragma once
#include <cassert>
#include <ostream>
#include "header.h"

namespace musings::http::headers {
    class ContentLengthHeader : public Header {
        std::size_t value_ = 0;
        bool empty_ = true;
        bool valid_ = true;

    public:
        ContentLengthHeader& operator=(std::size_t value) noexcept {
            value_ = value;
            empty_ = false;
            valid_ = true;
            return *this;
        }

        bool operator==(std::size_t value) const {
            return value_ == value;
        }

        void clear() noexcept override {
            value_ = 0;
            empty_ = true;
            valid_ = true;
        }

        bool empty() const noexcept override {
            return empty_;
        }

        /// Appends the header line's value(s).
        /// The value should be a singular natural number,
        /// but a list of equal natural numbers is accepted.
        /// (This resolves RFC 9110 §8.6 and RFC 9112 §6.3 #5.)
        void parse(std::string_view value) noexcept override;

        bool valid() const noexcept override {
            return valid_;
        }

        void write(std::ostream& out) const noexcept override {
            assert(valid());
            assert(!empty());
            out << "Content-Length: " << value_ << EndLine;
        }

        int value() const noexcept {
            assert(valid());
            return value_;
        }
    };
}
