#pragma once
#include <string>
#include <string_view>

namespace musings::posts {
    struct ParsedDocument {
        std::string title;
        std::string author;
        std::string description;
        std::string content;
    };

    class Parser {
    public:
        ParsedDocument parse(std::string_view content) const;
    };
}
