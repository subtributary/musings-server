#pragma once
#include <string>

namespace musings::markdown {
    struct Document {
        std::string html;

        std::string title;

        std::string summary;
    };
}
