#pragma once
#include "../logging/logging.h"

namespace musings::filesystem {
    inline constexpr std::string_view log_category = "filesystem";

    inline logging::Entry info(std::string_view what) {
        return logging::info(log_category, what);
    }

    inline logging::Entry warn(std::string_view what) {
        return logging::warn(log_category, what);
    }

    inline logging::Entry error(std::string_view what) {
        return logging::error(log_category, what);
    }
}