#pragma once
#include <string>

namespace musings::markdown {
    struct Document {
        std::string content_html;

        std::string title;

        std::string summary;
    };
}
