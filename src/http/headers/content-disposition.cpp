#include "content-disposition.h"

#include <ostream>

using namespace musings::http::headers;

void ContentDisposition::write(std::ostream& out) const {
    switch (value_) {
        case Unset:
            return;
        case Inline:
            out << "Content-Disposition: inline" << EndLine;
            return;
        case Attachment:
            out << "Content-Disposition: attachment" << EndLine;
            return;
    }
    assert("unexpected enum value");
}

void ContentDisposition::set_for(std::string_view content_type) {
    // Our filesystem code doesn't recognize file types that can't be inline,
    // so we can just do a simple check for the fallback value.
    if (content_type == "application/octet-stream")
        value_ = Attachment;
    else
        value_ = Unset;
}
