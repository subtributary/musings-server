#pragma once
#include <iostream>
#include <source_location>

#include "entry.h"

namespace musings::logging {
    /// Initializes and enables logging.
    void initialize(std::ostream& out = std::clog);

    Entry info(std::string_view where, std::string_view what);

    Entry warn(std::string_view where, std::string_view what);

    Entry error(std::string_view where, std::string_view what);
}
