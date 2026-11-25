#pragma once
#include <cassert>
#include "header.h"

namespace musings::http::headers {
    /// Transfer-Encoding header for requests.
    ///
    /// We don't accept content in requests. That rule is handled outside this
    /// class, but it does simplify what we need here: we only care if the
    /// encoding is "chunked" or unset because anything else must have content.
    class TransferEncodingHeader : public Header {
        bool empty_ = true;
        bool valid_ = true;

    public:
        void clear() noexcept override {
            empty_ = true;
            valid_ = true;
        }

        bool empty() const noexcept override {
            return empty_;
        }

        void parse(std::string_view value) noexcept override {
            empty_ = false;
            valid_ = equal(*split(value).rbegin(), "chunked");
        }

        bool valid() const noexcept override {
            return valid_;
        }

        /// No operation.
        ///
        /// The write method is used to output HTTP responses,
        /// but this header will only be used for requests.
        void write(std::ostream& out) const noexcept override {
            assert(false);
        }

        bool chunked() const noexcept {
            return !empty() && valid();
        }
    };
}
