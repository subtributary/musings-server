#include "content-length.h"

#include <algorithm>
#include <cassert>
#include <string>

using namespace musings::http::headers;

void ContentLengthHeader::parse(std::string_view value) noexcept {
    auto values = split(value);
    assert(!values.empty());
    const auto& first = *values.begin();

    // The value must be a positive integer.
    auto [parsed, valid] = to_natural(first);
    if (!valid)
        valid_ = false;

    // The values must be equal.
    if (!empty_ && value_ != parsed)
        valid_ = false;
    for (const auto& v : values) {
        if (v != first)
            valid_ = false;
    }

    value_ = parsed;
    empty_ = false;
}
