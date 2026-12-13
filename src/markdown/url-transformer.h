#pragma once
#include <string>
#include <string_view>

namespace musings::markdown {
    class UrlTransformer {
    public:
        virtual ~UrlTransformer() {}

        virtual std::string process(std::string_view input) const = 0;
    };
}
