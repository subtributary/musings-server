#include "parser.h"

using namespace musings::markdown;

ParsedDocument Parser::parse(std::string_view input) const {
    auto [fm_input, md_input]= split_frontmatter(input);

    auto fm = parse_frontmatter(fm_input);
    auto md = markdown_parser_.parse(md_input);

    return {
        .html = std::move(md.html),
        .title = fm.title.empty()
            ? std::move(md.title)
            : std::move(fm.title),
        .summary = fm.summary.empty()
            ? std::move(md.summary)
            : std::move(fm.summary),
    };
}
