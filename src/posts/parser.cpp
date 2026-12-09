#include "parser.h"

#include <md4c.h>

using namespace musings::posts;

namespace {
    struct Context {
        ParsedDocument document;

        bool expect_first_heading = true;
        bool in_first_heading = false;

        bool seen_first_paragraph = false;
        bool in_first_paragraph = false;
    };

    bool is_h1(MD_BLOCKTYPE type, void* detail) {
        if (type != MD_BLOCK_H)
            return false;
        return static_cast<MD_BLOCK_H_DETAIL*>(detail)->level == 1;
    }

    int on_enter_block(MD_BLOCKTYPE type, void* detail, void* userdata) {
        auto context = static_cast<Context*>(userdata);

        if (is_h1(type, detail)) {
            context->seen_first_heading = true;
            context->in_first_heading = true;
        }
        if (context->in_first_heading)
            return 0;

        return 0;
    }

    int on_leave_block(MD_BLOCKTYPE type, void* detail, void* userdata) {
        auto context = static_cast<Context*>(userdata);

        if (is_h1(type, detail))
            context->in_first_heading = false;
        if (context->in_first_heading)
            return 0;

        return 0;
    }

    int on_enter_span(MD_SPANTYPE type, void* detail, void* userdata) {
        auto context = static_cast<Context*>(userdata);
        return 0;
    }

    int on_leave_span(MD_SPANTYPE type, void* detail, void* userdata) {
        auto context = static_cast<Context*>(userdata);
        return 0;
    }

    int on_text(
        MD_TEXTTYPE type,
        const MD_CHAR* text,
        MD_SIZE size,
        void* userdata)
    {
        return 0;
    }
}

ParsedDocument Parser::parse(std::string_view content) const {
    // Skip UTF-8 byte order mark
    if (content.starts_with("\xef\xbb\xbf"))
        content.remove_prefix(3);

    auto [frontmatter, markdown] = split_frontmatter(content);

    Context context;

    //

    return context.document;
}
