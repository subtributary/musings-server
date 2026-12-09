#include "markdown.h"

#include <md4c.h>

using namespace musings::markdown;

namespace {
    struct Context {
        Markdown::Document document;

        bool expect_top_heading = true;
        bool in_top_heading = false;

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

        if (context->expect_top_heading) {
            context->expect_top_heading = false;
            if (is_h1(type, detail))
                context->in_top_heading = true;
        }
        if (context->in_top_heading)
            return 0;

        if (!context->seen_first_paragraph && type == MD_BLOCK_P) {
            context->seen_first_paragraph = true;
            context->in_first_paragraph = true;
        }

        return 0;
    }

    int on_leave_block(MD_BLOCKTYPE type, void* detail, void* userdata) {
        auto context = static_cast<Context*>(userdata);

        if (context->in_top_heading && is_h1(type, detail)) {
            context->in_top_heading = false;
            return 0;
        }

        if (context->in_first_paragraph && type == MD_BLOCK_P)
            context->in_first_paragraph = false;

        return 0;
    }

    int on_enter_span(MD_SPANTYPE type, void* detail, void* userdata) {
        auto context = static_cast<Context*>(userdata);

        if (context->in_top_heading)
            return 0;

        return 0;
    }

    int on_leave_span(MD_SPANTYPE type, void* detail, void* userdata) {
        auto context = static_cast<Context*>(userdata);

        if (context->in_top_heading)
            return 0;

        return 0;
    }

    int on_text(
        MD_TEXTTYPE type,
        const MD_CHAR* text,
        MD_SIZE size,
        void* userdata)
    {
        auto context = static_cast<Context*>(userdata);

        if (context->in_top_heading) {
            context->document.top_heading_text.append(text, size);
            return 0;
        }

        if (context->in_first_paragraph)
            context->document.first_paragraph_text.append(text, size);

        //

        return 0;
    }
}

std::string Markdown::parse(std::string_view input) {
    Context context;

    //
}
