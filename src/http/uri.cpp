#include "uri.h"

#include <ranges>
#include <stdexcept>

#include "encoding.h"

using namespace musings::http;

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
        auto path = percent_decode(raw);
        if (!path.has_value())
            return std::nullopt;
        result.path_ = *std::move(path);
        return result;
    }

    // If there is a path plus a query:

    auto path = percent_decode(raw.substr(0, qmark_pos));
    if (!path.has_value())
        return std::nullopt;
    result.path_ = *std::move(path);
    // todo: handle paths like "/_fonts/../article.md"...
    // ... probably in some required middleware.

    auto encoded_query = raw.substr(qmark_pos + 1);
    for (auto part : encoded_query | std::views::split('&')) {
        std::string_view kv(part.begin(), part.end());
        if (auto eq_pos = kv.find('='); eq_pos == std::string_view::npos) {
            auto key = percent_decode(kv);
            if (key == std::nullopt)
                return std::nullopt;
            result.query_.insert_or_assign(*std::move(key), "");
        } else {
            auto key = percent_decode(kv.substr(0, eq_pos));
            auto value = percent_decode(kv.substr(eq_pos + 1));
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

std::string Uri::to_string() const {
    if (query_.empty())
        return encode_url(path_);

    std::size_t length = path_.length();
    for (auto [k, v] : query_)
        length += k.length() + v.length() + 2;

    std::string result;
    result.reserve(length);

    result += encode_url(path_);

    auto query_i = query_.begin();
    result += '?';
    result += encode_url_part(query_i->first);
    result += '=';
    result += encode_url_part(query_i->second);
    for (++query_i; query_i != query_.end(); ++query_i) {
        result += '&';
        result += encode_url_part(query_i->first);
        result += '=';
        result += encode_url_part(query_i->second);
    }

    return result;
}
