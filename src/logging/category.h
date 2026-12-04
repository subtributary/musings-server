#pragma once
#include <cassert>
#include <string_view>

namespace musings::logging {
    enum class Category {
        Information,
        Warning,
        Error,
    };

    constexpr std::string_view to_string(Category category) {
        switch (category) {
            case Category::Information: return "INFO";
            case Category::Warning: return "WARN";
            case Category::Error: return "ERROR";
        }
        assert("unexpected enum value");
        return "";
    }
}
