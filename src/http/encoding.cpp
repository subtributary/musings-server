#include "encoding.h"

#include <algorithm>
#include <cassert>
#include <charconv>

using namespace musings::http;

std::optional<std::string> musings::http::percent_decode(
    std::string_view encoded)
{
    std::string result;
    result.reserve(encoded.size());

    std::size_t i = 0;
    while (i != encoded.size()) {
        if (encoded[i] == '%') {
            if (i + 2 >= encoded.size())
                return std::nullopt;

            unsigned char value = 0;
            const char* start = encoded.data() + i + 1;
            const char* end = start + 2;
            auto [ptr, ec] = std::from_chars(start, end, value, 16);
            if (ec != std::errc{} || ptr != end)
                return std::nullopt;

            result.push_back(static_cast<char>(value));
            i += 3;
        } else {
            result.push_back(encoded[i]);
            ++i;
        }
    }

    return result;
}

std::string musings::http::percent_encode(
    std::string_view unencoded,
    std::string_view allowed)
{
    static constexpr char hex[] = "0123456789abcdef";

    std::string encoded;
    encoded.reserve(unencoded.size() * 3);

    for (unsigned char c : unencoded) {
        if (std::ranges::binary_search(allowed, c))
            encoded.push_back(c);
        else {
            encoded.push_back('%');
            encoded.push_back(hex[(c >> 4) & 0x0f]);
            encoded.push_back(hex[c & 0x0f]);
        }
    }

    return encoded;
}
