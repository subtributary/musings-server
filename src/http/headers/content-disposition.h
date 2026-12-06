#pragma once
#include <cassert>

#include "header.h"

namespace musings::http::headers {
    /// Content-Disposition header for HTTP responses.
    ///
    /// The header is not part of the HTTP standard.
    /// It is defined in its own RFC: RFC 6266.
    class ContentDisposition : public Header {
    public:
        enum Value {
            Unset, Inline, Attachment
        };

    private:
        Value value_ = Unset;

    public:
        ContentDisposition& operator=(Value value) noexcept {
            value_ = value;
            return *this;
        }

        void clear() noexcept override {
            value_ = Unset;
        }

        bool empty() const noexcept override {
            return value_ == Unset;
        }

        /// No operation.
        ///
        /// The parse method is used to parse HTTP requests,
        /// but this header will only be used for responses.
        void parse(std::string_view value) noexcept override {
            assert(false);
        }

        void write(std::ostream& out) const override;

        /// Sets the header appropriately for a specific content type.
        void set_for(std::string_view content_type);
    };
}