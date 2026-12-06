#pragma once
#include <optional>
#include <string>
#include <string_view>

namespace musings::http {
    /// Decodes a percent-encoded value per RFC 3986 §2.1.
    std::optional<std::string> percent_decode(std::string_view encoded);

    /// Percent-encode a string per RFC 3986 §2.1,
    /// differing in that the allowed characters can be specified.
    ///
    /// @param unencoded The value to encode.
    /// @param allowed A sorted string of characters to not encode.
    std::string percent_encode(
        std::string_view unencoded,
        std::string_view allowed);

    /// Percent-encodes a full URL leaving slashes as-is.
    /// To encode part of a URL, use `encode_url_part`.
    ///
    /// Characters that are not encoded are those defined in RFC 3986 §2.3
    /// plus the forward slash ('/').
    inline std::string encode_url(std::string_view unencoded) {
        constexpr auto allowed
            = "-./0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ_abcdefghijklmnopqrstuvwxyz~";
        return percent_encode(unencoded, allowed);
    }

    /// Percent-encodes a value for use as part of a URL.
    ///
    /// Characters that are not encoded are those defined in RFC 3986 §2.3.
    inline std::string encode_url_part(std::string_view unencoded) {
        constexpr auto allowed
            = "-.0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ_abcdefghijklmnopqrstuvwxyz~";
        return percent_encode(unencoded, allowed);
    }
}
