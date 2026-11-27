#pragma once
#include <cassert>
#include <ostream>

#include "header.h"

namespace musings::http::headers {
    class AllowHeader : public Header {
    public:
        enum Value {
            Get, Head, Options
        };

    private:
        std::vector<Value> values_;

    public:
        void clear() noexcept override {
            values_.clear();
        }

        bool empty() const noexcept override {
            return values_.empty();
        }

        /// No operation.
        ///
        /// The parse method is used to parse HTTP requests,
        /// but this header will only be used for responses.
        void parse(std::string_view value) noexcept override {
            assert(false);
        }

        void write(std::ostream& out) const noexcept override;

        void add(Value value) noexcept;

        const std::vector<Value>& values() const noexcept {
            return values_;
        }
    };
}
