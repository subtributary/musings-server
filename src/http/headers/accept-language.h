#pragma once
#include <cassert>
#include <span>
#include "header.h"

namespace musings::http::headers {
    class AcceptLanguageHeader : public Header {
    public:
        struct Value {
            std::string locale;
            float quality = 1.0;

            bool operator==(const Value&) const = default;
        };

    private:
        std::vector<Value> values_;
        bool valid_ = true;

    public:
        void clear() noexcept override {
            values_.clear();
            valid_ = true;
        }

        bool empty() const noexcept override {
            return values_.empty();
        }

        void parse(std::string_view value) noexcept override;

        /// No operation.
        ///
        /// The write method is used to output HTTP responses,
        /// but this header will only be used for requests.
        void write(std::ostream& out) const noexcept override {
            assert(false);
        }

        bool valid() const noexcept override {
            return valid_;
        }

        /// Chooses thest matching option per the user's preferences.
        /// If no match is found, an empty string is returned.
        std::string_view choose(std::span<const std::string> options) noexcept;

        /// @note Use `choose` to choose the best value.
        const std::vector<Value>& values() const noexcept {
            return values_;
        }

    private:
        static bool has_prefix(
            std::string_view locale,
            std::string_view prefix) noexcept;

        /// Parses a Value out of a header list item.
        Value parse_value(std::string_view value) noexcept;
    };
}
