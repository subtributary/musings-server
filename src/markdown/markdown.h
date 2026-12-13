#pragma once

#include <md4c.h>
#include <string>
#include <string_view>

#include "url-transformer.h"

namespace musings::markdown {
    struct ParsedMarkdown {
        std::string html;
        std::string title;
        std::string summary;
    };

    class MarkdownParser {
        MD_PARSER parser_;
        const UrlTransformer& url_transformer_;

    public:
        explicit MarkdownParser(const UrlTransformer& url_transformer);

        ParsedMarkdown parse(std::string_view input) const;
    };
}
