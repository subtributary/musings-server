#include "header.h"

#include <algorithm>
#include <cassert>
#include <charconv>
#include <ranges>

using namespace musings::http::headers;

namespace {
    /// Trim whitespace from header value per RFC 9110 §5.2-3.
    std::string_view trim(std::string_view sv) noexcept {
        /// The value will not have CR or LF, because those are parsed earlier;
        /// and the only other valid whitespace in this context is SP and TB.
        constexpr auto whitespace = " \t";

        auto start = sv.find_first_not_of(whitespace);
        if (start != std::string_view::npos)
            sv.remove_prefix(start);

        auto end = sv.find_last_of(whitespace);
        if (end != std::string_view::npos)
            sv.remove_suffix(end);

        return sv;
    }

    // Locale-independent string to number conversion.
    template<typename T>
    std::pair<T, bool> to_number(std::string_view value) noexcept {
        T result;
        auto start = value.data(), end = value.data() + value.size();
        auto [ptr, ec] = std::from_chars(start, end, result);

        // Not a number or not entirely a number.
        if (ec != std::errc{} || ptr != end)
            return std::make_pair(result, false);

        return std::make_pair(result, true);
    }
}

bool Header::equal(std::string_view a, std::string_view b) noexcept {
    auto compare = [](unsigned char au, unsigned char bu) {
        return std::tolower(au) == std::tolower(bu);
    };
    return std::ranges::equal(a, b, compare);
}

std::vector<std::string> Header::split(
    std::string_view value, char delimiter) noexcept
{
    auto splits = value
        | std::views::split(delimiter)
        | std::views::transform([](auto&& sub) {
            return trim(std::string_view{sub.begin(), sub.end()});
        });
    return {splits.begin(), splits.end()};
}

std::pair<float, bool> Header::to_float(std::string_view v) noexcept {
    return to_number<float>(v);
}

std::pair<int, bool> Header::to_int(std::string_view v) noexcept {
    return to_number<int>(v);
}

std::pair<int, bool> Header::to_natural(std::string_view v) noexcept {
    auto [result, valid] = to_number<int>(v);
    if (!valid || result < 0)
        return std::make_pair(result, false);
    return std::make_pair(result, true);
}
