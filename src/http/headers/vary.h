#pragma once
#include <cassert>
#include <ostream>

#include "header.h"

namespace musings::http::headers {
    /// Vary header used for responses.
    ///
    /// The values are hard-coded to be what Musings supports.
    class VaryHeader : public Header {
        bool empty_ = true;

    public:
        void clear() noexcept override {
            empty_ = true;
        }

        bool empty() const noexcept override {
            return empty_;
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
            out << "Vary: Accept-Language" << EndLine;
        }

        bool enabled() const {
            return !empty_;
        }

        /// Enable the header so that it will be sent.
        /// This is the opposite of `clear`.
        void enable() {
            empty_ = false;
        }
    };
}