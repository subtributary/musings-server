#include "content-type.h"

#include <cassert>
#include <ostream>

using namespace musings::http::headers;

void ContentTypeHeader::write(std::ostream& out) const {
    assert(!empty());

    // Trust the value since it comes from us and not the user.
    out << "Content-Type: " << value_ << EndLine;

    // The options header is defined in RFC 6266.
    // It should be included for better security.
    out << "X-Content-Type-Options: nosniff" << EndLine;
}
