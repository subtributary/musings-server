#pragma once

#include <sstream>
#include <string>

#include "category.h"
#include "conversion.h"

namespace musings::logging {
    class Entry {
        std::ostream* out_;
        std::ostringstream buffer_;

    public:
        Entry(const Entry&) = delete;

        Entry(
            std::ostream* out,
            Category category,
            std::string_view where,
            std::string_view what);

        ~Entry() noexcept;

        /// Adds additional context or a field to the log entry.
        template<ToStringable T>
        Entry& field(std::string_view name, const T& value) {
            field(name, std::to_string(value));
            return *this;
        }

        Entry& field(std::string_view name, std::string_view value);
    };
}
