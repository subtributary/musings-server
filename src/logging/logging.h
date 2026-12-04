#pragma once
#include <iostream>

#include "entry.h"

namespace musings::logging {
    /// Initializes and enables logging.
    void initialize();

    Entry info(std::string_view where, std::string_view what);

    Entry warn(std::string_view where, std::string_view what);

    Entry error(std::string_view where, std::string_view what);
}
