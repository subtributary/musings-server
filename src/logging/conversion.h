#pragma once
#include <string>

namespace musings::logging {
    template<typename T>
    concept ToStringable = requires(T v)
    {
        { std::to_string(v) } -> std::same_as<std::string>;
    };
}
