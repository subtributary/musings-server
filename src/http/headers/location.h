#pragma once
#include "header.h"

namespace musings::http::headers {
    class LocationHeader : public Header {
        std::string value_;

    public:
        /// @warning Do not call this with an untrusted value.
        LocationHeader& operator=(std::string_view value) noexcept {
            value_ = value;
            return *this;
        }

        bool operator==(std::string_view value) const {
            return value_ == value;
        }

        void clear() noexcept override {
            value_.clear();
        }

        bool empty() const noexcept override {
            return value_.empty();
        }

        /// No operation.
        ///
        /// The parse method is used to parse HTTP requests,
        /// but this header will only be used for responses.
        void parse(std::string_view value) noexcept override {
            assert(false);
        }

        void write(std::ostream& out) const noexcept override {
            assert(!empty());
            // Trust the value since it comes from us and not the user.
            out << "Location: " << value_ << EndLine;
        }
    };
}
