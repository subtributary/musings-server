#include "entry.h"

#include <chrono>
#include <syncstream>

#include "sanitized.h"

using namespace musings::logging;

Entry::Entry(
    std::ostream* out,
    Category category,
    std::string_view where,
    std::string_view what)
    : out_(out)
{
    auto now = std::chrono::system_clock::now();
    auto now_seconds = std::chrono::floor<std::chrono::seconds>(now);

    // Go ahead and write the main log line.
    buffer_ << std::format(
        "{:%F %T} [{}] [{}] {}\n",
        now_seconds,
        to_string(category),
        Sanitized{where},
        Sanitized{what});
}

Entry::~Entry() noexcept {
    try {
        if (out_ != nullptr)
            std::osyncstream(*out_) << buffer_.view();
    } catch (...) {}
}

Entry& Entry::field(std::string_view name, std::string_view value) {
    buffer_ << std::format(
        "    - {}: {}\n",
        Sanitized{name},
        Sanitized{value});
    return *this;
}
