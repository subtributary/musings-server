#pragma once
#include <cassert>

#include "header.h"

namespace musings::http::headers {
    /// Header for Content-Type and X-Content-Type-Options.
    class ContentTypeHeader : public Header {
        std::string value_;

    public:
        /// @warning Do not call this with an untrusted value.
        ContentTypeHeader& operator=(std::string_view value) noexcept {
            value_ = value;
            return *this;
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

        /// If the header value is set,
        /// writes both Content-Type and X-Content-Type-Options headers.
        void write(std::ostream& out) const override;
    };
}
