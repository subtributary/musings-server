#include "allow.h"

#include <algorithm>

using namespace musings::http::headers;

namespace {
    constexpr std::string_view to_string(AllowHeader::Value value) {
        switch (value) {
            case AllowHeader::Value::Get: return "GET";
            case AllowHeader::Value::Head: return "HEAD";
            case AllowHeader::Value::Options: return "OPTIONS";
        }
        assert("unexpected enum value");
        return "";
    }
}

void AllowHeader::write(std::ostream& out) const noexcept {
    out << "Allow: ";

    if (values_.empty()) {
        out << EndLine;
        return;
    }

    out << to_string(values_[0]);
    for (std::size_t i = 1; i != values_.size(); ++i)
        out << ", " << to_string(values_[i]);

    out << EndLine;
}

void AllowHeader::add(Value value) noexcept {
    auto it = std::ranges::lower_bound(values_, value);
    if (it != values_.end() && *it == value)
        return;
    values_.insert(it, value);
}
