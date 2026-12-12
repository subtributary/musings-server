#include "markdown.h"

#include <format>
#include <md4c.h>
#include <unordered_map>

#include "entities.h"

using namespace musings::markdown;

namespace {
    struct Context {
        Document document;

        bool expect_title = true;
        bool in_title = false;

        bool seen_first_paragraph = false;
        bool in_first_paragraph = false;

        int image_nesting_level = 0;
    };

    std::string escape_attribute(std::string_view sv) {
        // The `escape_text` function is also valid for attributes,
        // but I want to be precise in what needs to be escaped.
        // Attributes require fewer characters to be escaped than text does.
        std::string result;
        for (unsigned char c : sv) {
            switch (c) {
                case '&': result += "&amp;"; break;
                case '\'': result += "&#39;"; break;
                case '"': result += "&quot;"; break;
                default: result += c; break;
            }
        }
        return result;
    }

    std::string escape_url_attribute(std::string_view sv) {
        // There is no syntax difference between attributes and url attributes.
        // Normally, urls are validated to prevent malicious values,
        // but we trust the user since they are the website creator.
        // The functions are separate to facilitate potential future changes.
        return escape_attribute(sv);
    }

    std::string escape_text(std::string_view sv) {
        std::string result;
        for (unsigned char c : sv) {
            switch (c) {
                case '<': result += "&lt;"; break;
                case '>': result += "&gt;"; break;
                case '&': result += "&amp;"; break;
                case '\'': result += "&#39;"; break;
                case '"': result += "&quot;"; break;
                default: result += c; break;
            }
        }
        return result;
    }

    /// Alternative to a bunch of `static_cast`s from `userdata`.
    union Detail {
        void* raw;
        MD_BLOCK_ADMONITION_DETAIL* admonition;
        MD_BLOCK_CODE_DETAIL* code;
        MD_BLOCK_FOOTNOTE_DEF_DETAIL* footnote_def;
        MD_BLOCK_H_DETAIL* h;
        MD_BLOCK_OL_DETAIL* ol;
        MD_SPAN_A_DETAIL* a;
        MD_SPAN_IMG_DETAIL* img;
        MD_SPAN_FOOTNOTE_REF_DETAIL* footnote_ref;
    };

#define MAPPING(a, b, c) { a, { .enter = b, .exit = c } }

    struct Mapping {
        std::string_view enter;
        std::string_view exit;
    };

    /// Simple direct mappings from block types to HTML.
    std::unordered_map<MD_BLOCKTYPE, Mapping> block_mappings = {
        MAPPING(MD_BLOCK_ADMONITION, "<div>", "</div>"),
        MAPPING(MD_BLOCK_CODE, "<pre><code>", "</code></pre>"),
        MAPPING(MD_BLOCK_DOC, "<article>", "</article>"),
        MAPPING(MD_BLOCK_FOOTNOTE_DEF, "<li>", "</li>"),
        MAPPING(MD_BLOCK_FOOTNOTE_DEF_SECTION, "<section class='footnotes'><ol>", "</ol></section>"),
        MAPPING(MD_BLOCK_HR, "<hr>", ""),
        MAPPING(MD_BLOCK_LI, "<li>", "</li>"),
        MAPPING(MD_BLOCK_OL, "<ol>", "</ol>"),
        MAPPING(MD_BLOCK_QUOTE, "<blockquote>", "</blockquote>"),
        MAPPING(MD_BLOCK_UL, "<ul>", "</ul>"),
    };

    void on_enter_admonition(Context* c, const MD_BLOCK_ADMONITION_DETAIL* d) {
        c->document.content_html.append(std::format(
            "<div class='admonition admonition-{}'>",
            escape_attribute({d->type.text, d->type.size})));
    }

    void on_enter_code(Context* c, const MD_BLOCK_CODE_DETAIL* d) {
        if (d->lang.text == nullptr) {
            c->document.content_html.append("<pre><code>");
            return;
        }

        c->document.content_html.append(std::format(
            "<pre><code class='language-{}'>",
            escape_attribute({d->lang.text, d->lang.size})));
    }

    void on_enter_footnote_def(Context* c, const MD_BLOCK_FOOTNOTE_DEF_DETAIL* d) {
        c->document.content_html.append(std::format(
            "<li class='footnote' id='footnote-{}'>",
            d->id));
    }

    void on_enter_h(Context* c, const MD_BLOCK_H_DETAIL* d) {
        if (c->expect_title && d->level == 1) {
            c->in_title = true;
            return;
        }

        c->document.content_html.append(std::format("<h{}>",  d->level));
    }

    void on_exit_h(Context* c, const MD_BLOCK_H_DETAIL* d) {
        if (!c->in_title)
            c->document.content_html.append(std::format("</h{}>", d->level));
        c->in_title = false;
    }

    void on_enter_ol(Context* c, const MD_BLOCK_OL_DETAIL* d) {
        c->document.content_html.append(std::format(
            "<ol start='{}'>",
            d->start));
    }

    void on_enter_p(Context* c) {
        if (!c->seen_first_paragraph) {
            c->seen_first_paragraph = true;
            c->in_first_paragraph = true;
        }

        c->document.content_html.append("<p>");
    }

    void on_exit_p(Context* c) {
        c->in_first_paragraph = false;
        c->document.content_html.append("</p>");
    }

    int on_enter_block(MD_BLOCKTYPE type, void* detail, void* userdata) {
        Detail d { .raw = detail };
        auto ctx = static_cast<Context*>(userdata);

        switch (type) {
            case MD_BLOCK_ADMONITION: on_enter_admonition(ctx, d.admonition); break;
            case MD_BLOCK_CODE: on_enter_code(ctx, d.code); break;
            case MD_BLOCK_FOOTNOTE_DEF: on_enter_footnote_def(ctx, d.footnote_def); break;
            case MD_BLOCK_H: on_enter_h(ctx, d.h); break;
            case MD_BLOCK_OL: on_enter_ol(ctx, d.ol); break;
            case MD_BLOCK_P: on_enter_p(ctx); break;
            default:
                if (auto m = block_mappings.find(type); m != block_mappings.end())
                    ctx->document.content_html.append(m->second.enter);
                break;
        }

        // Do not expect the title after the first block in the document.
        if (type != MD_BLOCK_DOC)
            ctx->expect_title = false;

        return 0;
    }

    int on_leave_block(MD_BLOCKTYPE type, void* detail, void* userdata) {
        Detail d { .raw = detail };
        auto ctx = static_cast<Context*>(userdata);

        switch (type) {
            case MD_BLOCK_H: on_exit_h(ctx, d.h); break;
            case MD_BLOCK_P: on_exit_p(ctx); break;
            default:
                if (auto m = block_mappings.find(type); m != block_mappings.end())
                    ctx->document.content_html.append(m->second.exit);
                break;
        }

        return 0;
    }

    std::unordered_map<MD_SPANTYPE, Mapping> span_mappings = {
        MAPPING(MD_SPAN_A, "<a>", "</a>"),
        MAPPING(MD_SPAN_CODE, "<code>", "</code>"),
        MAPPING(MD_SPAN_DEL, "<del>", "</del>"),
        MAPPING(MD_SPAN_EM, "<em>", "</em>"),
        MAPPING(MD_SPAN_INS, "<ins>", "</ins>"),
        MAPPING(MD_SPAN_MARK, "<mark>", "</mark>"),
        MAPPING(MD_SPAN_STRONG, "<strong>", "</strong>"),
    };

    void on_enter_a(Context* c, const MD_SPAN_A_DETAIL* d) {
        std::string_view href{d->href.text, d->href.size};
        std::string_view title{d->title.text, d->title.size};

        if (title.empty()) {
            c->document.content_html.append(std::format(
                "<a href='{}'>",
                escape_url_attribute(href)));
            return;
        }

        c->document.content_html.append(std::format(
            "<a href='{}' title='{}'>",
            escape_url_attribute(href),
            escape_attribute(title)));
    }

    void on_enter_footnote_ref(Context* c, const MD_SPAN_FOOTNOTE_REF_DETAIL* d) {
        c->document.content_html.append(std::format(
            "<sup><a"
                " class='footnote-reference'"
                " href='#footnote-{}'"
                " id='footnote-reference-{}'"
            ">{}</a></sup>",
            d->id, d->id, d->id));
    }

    void on_enter_img(Context* c, const MD_SPAN_IMG_DETAIL* d) {
        c->image_nesting_level++;

        // Leave the tag open because the following text goes into `alt`.
        c->document.content_html.append(std::format(
            "<img src='{}' alt='",
            escape_url_attribute({d->src.text, d->src.size})));
    }

    void on_leave_img(Context* c, const MD_SPAN_IMG_DETAIL* d) {
        c->image_nesting_level--;

        std::string_view title{d->title.text, d->title.size};

        if (title.empty()) {
            c->document.content_html.append("'>");
            return;
        }

        c->document.content_html.append(std::format(
            "' title='{}'>",
            escape_attribute(title)));
    }

    int on_enter_span(MD_SPANTYPE type, void* detail, void* userdata) {
        Detail d { .raw = detail };
        auto ctx = static_cast<Context*>(userdata);

        // The title block cannot be formatted.
        if (ctx->in_title)
            return 0;

        // If inside an image, ignore everything except nested images.
        if (type != MD_SPAN_IMG && ctx->image_nesting_level > 0)
            return 0;

        switch (type) {
            case MD_SPAN_A: on_enter_a(ctx, d.a); break;
            case MD_SPAN_IMG: on_enter_img(ctx, d.img); break;
            case MD_SPAN_FOOTNOTE_REF: on_enter_footnote_ref(ctx, d.footnote_ref); break;
            default:
                if (auto m = span_mappings.find(type); m != span_mappings.end())
                    ctx->document.content_html.append(m->second.enter);
                break;
        }

        return 0;
    }

    int on_leave_span(MD_SPANTYPE type, void* detail, void* userdata) {
        Detail d { .raw = detail };
        auto ctx = static_cast<Context*>(userdata);

        // The title block cannot be formatted.
        if (ctx->in_title)
            return 0;

        // If inside an image, ignore everything except images.
        if (type != MD_SPAN_IMG && ctx->image_nesting_level > 0)
            return 0;

        switch (type) {
            case MD_SPAN_IMG: on_leave_img(ctx, d.img); break;
            default:
                if (auto m = span_mappings.find(type); m != span_mappings.end())
                    ctx->document.content_html.append(m->second.exit);
                break;
        }

        return 0;
    }

    void on_break(Context* ctx, bool hard) {
        if (ctx->in_title) {
            ctx->document.title.append(" ");
            return;
        }

        if (ctx->in_first_paragraph)
            ctx->document.summary.append(" ");

        if (hard && ctx->image_nesting_level == 0)
            ctx->document.content_html.append("<br>");
        else
            ctx->document.content_html.append(" ");
    }

    void on_entity(Context* ctx, std::string_view name) {
        std::string_view value;
        if (ctx->in_title || ctx->in_first_paragraph)
            value = lookup_entity({name.data(), name.size()});

        if (ctx->in_title)
            ctx->document.title.append(value);

        if (ctx->in_first_paragraph)
            ctx->document.summary.append(value);

        ctx->document.content_html.append(name);
    }

    void on_text(Context* ctx, std::string_view text) {
        if (ctx->in_title) {
            ctx->document.title.append(text);
            return;
        }

        if (ctx->in_first_paragraph)
            ctx->document.summary.append(text);

        if (ctx->image_nesting_level > 0)
            ctx->document.content_html.append(escape_attribute(text));
        else
            ctx->document.content_html.append(escape_text(text));
    }

    int on_text(
        MD_TEXTTYPE type,
        const MD_CHAR* text,
        MD_SIZE size,
        void* userdata)
    {
        auto ctx = static_cast<Context*>(userdata);

        switch (type) {
            case MD_TEXT_BR: on_break(ctx, true); break;
            case MD_TEXT_SOFTBR: on_break(ctx, false); break;
            case MD_TEXT_NULLCHAR: on_text(ctx, "\ufffd"); break;
            case MD_TEXT_ENTITY: on_entity(ctx, {text, size}); break;
            default: on_text(ctx, {text, size}); break;
        }

        return 0;
    }
}

Document musings::markdown::parse_markdown(std::string_view input) {
    MD_PARSER parser = {
        .abi_version = 0,
        .flags = MD_DIALECT_COMMONMARK
            | MD_FLAG_ADMONITIONS
            | MD_FLAG_FOOTNOTES
            | MD_FLAG_HIGHLIGHT
            | MD_FLAG_INSERT
            | MD_FLAG_NOHTML
            | MD_FLAG_STRIKETHROUGH,
        .enter_block = on_enter_block,
        .leave_block = on_leave_block,
        .enter_span = on_enter_span,
        .leave_span = on_leave_span,
        .text = on_text,
        .debug_log = nullptr,
        .syntax = nullptr,
    };

    Context context;

    md_parse(input.data(), input.size(), &parser, &context);

    return context.document;
}
