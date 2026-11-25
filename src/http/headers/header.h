#pragma once
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace musings::http::headers {
    /// Base class for all headers.
    class Header {
    public:
        Header() = default;

        virtual ~Header() = default;

        /// Clear the header's value and any validity flags.
        virtual void clear() noexcept = 0;

        /// Returns whether the header is set.
        virtual bool empty() const noexcept = 0;

        /// Updates the header per a header line's value.
        /// For singleton headers, this is a set;
        /// for list headers, this is an append.
        ///
        /// @note The value is expected to be trimmed of whitespace.
        virtual void parse(std::string_view value) noexcept = 0;

        virtual bool valid() const noexcept { return true; }

        /// If the header is set, writes the header line including CRLF.
        virtual void write(std::ostream& out) const noexcept = 0;

    protected:
        static constexpr auto EndLine = "\r\n";

        /// Case-insensitive ASCII string comparison.
        static bool equal(std::string_view a, std::string_view b) noexcept;

        /// Splits a header value around a delimiter and trims the results.
        static std::vector<std::string> split(
            std::string_view value, char delimiter = ',') noexcept;

        /// Locale-independent string to float conversion.
        static std::pair<float, bool> to_float(std::string_view v) noexcept;

        /// Locale-independent string to int conversion.
        static std::pair<int, bool> to_int(std::string_view v) noexcept;

        /// Locale-independent string to natural number conversion.
        static std::pair<int, bool> to_natural(std::string_view v) noexcept;
    };
}
