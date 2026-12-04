#include "logging.h"

#include <mutex>

using namespace musings::logging;

namespace {
    std::ostream* out_ = nullptr;
    std::mutex mutex_;
}

void musings::logging::initialize(std::ostream& out) {
    std::lock_guard lock(mutex_);
    out_ = &out;
}

Entry musings::logging::info(std::string_view where, std::string_view what) {
    std::lock_guard lock(mutex_);
    return Entry(out_, Category::Information, where, what);
}

Entry musings::logging::warn(std::string_view where, std::string_view what) {
    std::lock_guard lock(mutex_);
    return Entry(out_, Category::Information, where, what);
}

Entry musings::logging::error(std::string_view where, std::string_view what) {
    std::lock_guard lock(mutex_);
    return Entry(out_, Category::Information, where, what);
}
