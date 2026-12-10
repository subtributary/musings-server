#pragma once
#include <string_view>

namespace musings::markdown {
    std::string_view lookup_entity(std::string_view name);
}
