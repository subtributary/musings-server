#include "connection.h"

#include <cassert>
#include <ostream>

using namespace musings::http::headers;

void ConnectionHeader::parse(std::string_view value) noexcept {
    valid_ = true;

    if (value.empty())
        value_ = Unset;
    else if (equal(value, "keep-alive"))
        value_ = KeepAlive;
    else if (equal(value, "close"))
        value_ = Close;
    else
        valid_ = false;
}

void ConnectionHeader::write(std::ostream& out) const noexcept {
    assert(valid());
    assert(!empty());

    switch (value_) {
        case KeepAlive:
            out << "Connection: keep-alive" << EndLine;
            break;
        case Close:
            out << "Connection: close" << EndLine;
            break;
        case Unset:
            break;
    }
}
