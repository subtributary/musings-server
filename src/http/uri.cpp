#include "uri.h"

#include <charconv>
#include <ranges>
#include <stdexcept>

using namespace musings::http;

namespace {
    std::optional<std::string> try_decode(std::string_view encoded) {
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
}

std::optional<Uri> Uri::parse(std::string_view raw) {
    using namespace std::string_view_literals;
    if (raw.find_first_of("\0\\"sv) != std::string_view::npos)
        return std::nullopt;

    Uri result;
    result.raw_ = raw;

    // Browsers rarely send the fragment, but we trim it just in case.
    auto hash_pos = raw.find('#');
    if (hash_pos != std::string_view::npos)
        raw = raw.substr(0, hash_pos);

    auto qmark_pos = raw.find('?');

    // If there is only a path without a query.
    if (qmark_pos == std::string_view::npos) {
        auto path = try_decode(raw);
        if (!path.has_value())
            return std::nullopt;
        result.path_ = *std::move(path);
        return result;
    }

    // If there is a path plus a query:

    auto path = try_decode(raw.substr(0, qmark_pos));
    if (!path.has_value())
        return std::nullopt;
    result.path_ = *std::move(path);

    auto encoded_query = raw.substr(qmark_pos + 1);
    for (auto part : encoded_query | std::views::split('&')) {
        std::string_view kv(part.begin(), part.end());
        if (auto eq_pos = kv.find('='); eq_pos == std::string_view::npos) {
            auto key = try_decode(kv);
            if (key == std::nullopt)
                return std::nullopt;
            result.query_.insert_or_assign(*std::move(key), "");
        } else {
            auto key = try_decode(kv.substr(0, eq_pos));
            auto value = try_decode(kv.substr(eq_pos + 1));
            if (!key.has_value() || !value.has_value())
                return std::nullopt;
            result.query_.insert_or_assign(*std::move(key), *std::move(value));
        }
    }

    return result;
}

Uri::Uri(std::string_view raw) {
    auto uri = parse(raw);
    if (!uri.has_value())
        throw std::runtime_error("uri cannot be parsed.");
    *this = *std::move(uri);
}
