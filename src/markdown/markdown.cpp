#include "markdown.h"

#include <format>
#include <md4c.h>
#include <unordered_map>

#include "entities.h"
#include "logging.h"
#include "url-transformer.h"

using namespace musings::markdown;

namespace {
    struct Context : ParsedMarkdown {
        const UrlTransformer& url_transformer;

        bool expect_title = true;
        bool in_title = false;

        bool seen_first_paragraph = false;
        bool in_first_paragraph = false;

        int image_nesting_level = 0;
    };

    /// HTML-escapes text coming from valid Markdown.
    std::string escape(std::string_view text) {
        // Only escape characters that are valid text in Markdown but not HTML.
        //
        // Of note is the ampersand, which is normally escaped in HTML.
        // Its syntax and semantics are the same in Commonmark and HTML,
        // so it intentionally falls through here to keep its meaning.
        std::string result;
        for (unsigned char c : text) {
            switch (c) {
                case '\0': result += "\ufffd"; break;
                case '<': result += "&lt;"; break;
                case '>': result += "&gt;"; break;
                case '\'': result += "&#39;"; break;
                case '"': result += "&quot;"; break;
                default: result += c; break;
            }
        }
        return result;
    }

    /// Resolves a character reference such as `&amp;` or `&#41;`.
    /// If the reference is invalid, it is returned untransformed.
    std::string resolve(std::string_view reference) {
        if (reference.starts_with("&#") && reference.ends_with(';')) {
            if (reference.length() < 4)
                return std::string{reference};
            const char* start = reference.data() + 2;
            const char* end = reference.data() + reference.size() - 1;

            int base = 10;
            if (*start == 'x' || *start == 'X') {
                start++;
                base = 16;
            }

            std::uint32_t cp;
            auto [ptr, ec] = std::from_chars(start, end, cp, base);
            if (ec != std::errc{} || ptr != end)
                return std::string{reference};

            std::string result;
            if (cp <= 0x7F) {
                result.push_back(static_cast<char>(cp));
            } else if (cp <= 0x7FF) {
                result.push_back(static_cast<char>(0xC0 | (cp >> 6)));
                result.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
            } else if (cp <= 0xFFFF) {
                if (cp >= 0xD800 && cp <= 0xDFFF) // UTF-16 surrogate halves
                    return std::string{reference};
                result.push_back(static_cast<char>(0xE0 | (cp >> 12)));
                result.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
                result.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
            } else if (cp <= 0x10FFFF) {
                result.push_back(static_cast<char>(0xF0 | (cp >> 18)));
                result.push_back(static_cast<char>(0x80 | ((cp >> 12) & 0x3F)));
                result.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
                result.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
            } else {
                return std::string{reference};
            }
            return result;
        }

        auto value = lookup_entity(reference);
        if (value != std::string_view{})
            return std::string{value};

        return std::string{reference};
    }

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
        c->html.append(std::format(
            "<div class='admonition admonition-{}'>",
            escape({d->type.text, d->type.size})));
    }

    void on_enter_code(Context* c, const MD_BLOCK_CODE_DETAIL* d) {
        if (d->lang.text == nullptr) {
            c->html.append("<pre><code>");
            return;
        }

        c->html.append(std::format(
            "<pre><code class='language-{}'>",
            escape({d->lang.text, d->lang.size})));
    }

    void on_enter_footnote_def(Context* c, const MD_BLOCK_FOOTNOTE_DEF_DETAIL* d) {
        c->html.append(std::format(
            "<li class='footnote' id='footnote-{}'>",
            d->id));
    }

    void on_enter_h(Context* c, const MD_BLOCK_H_DETAIL* d) {
        if (c->expect_title && d->level == 1) {
            c->in_title = true;
            return;
        }

        c->html.append(std::format("<h{}>",  d->level));
    }

    void on_exit_h(Context* c, const MD_BLOCK_H_DETAIL* d) {
        if (!c->in_title)
            c->html.append(std::format("</h{}>", d->level));
        c->in_title = false;
    }

    void on_enter_ol(Context* c, const MD_BLOCK_OL_DETAIL* d) {
        c->html.append(std::format("<ol start='{}'>", d->start));
    }

    void on_enter_p(Context* c) {
        if (!c->seen_first_paragraph) {
            c->seen_first_paragraph = true;
            c->in_first_paragraph = true;
        }

        c->html.append("<p>");
    }

    void on_exit_p(Context* c) {
        c->in_first_paragraph = false;
        c->html.append("</p>");
    }

    int on_enter_block(MD_BLOCKTYPE type, void* detail, void* userdata) {
        auto ctx = static_cast<Context*>(userdata);

        switch (type) {
            case MD_BLOCK_ADMONITION:
                on_enter_admonition(ctx, static_cast<MD_BLOCK_ADMONITION_DETAIL*>(detail));
                break;
            case MD_BLOCK_CODE:
                on_enter_code(ctx, static_cast<MD_BLOCK_CODE_DETAIL*>(detail));
                break;
            case MD_BLOCK_FOOTNOTE_DEF:
                on_enter_footnote_def(ctx, static_cast<MD_BLOCK_FOOTNOTE_DEF_DETAIL*>(detail));
                break;
            case MD_BLOCK_H:
                on_enter_h(ctx, static_cast<MD_BLOCK_H_DETAIL*>(detail));
                break;
            case MD_BLOCK_OL:
                on_enter_ol(ctx, static_cast<MD_BLOCK_OL_DETAIL*>(detail));
                break;
            case MD_BLOCK_P:
                on_enter_p(ctx);
                break;
            default:
                if (auto m = block_mappings.find(type); m != block_mappings.end())
                    ctx->html.append(m->second.enter);
                break;
        }

        // Do not expect the title after the first block in the document.
        if (type != MD_BLOCK_DOC)
            ctx->expect_title = false;

        return 0;
    }

    int on_leave_block(MD_BLOCKTYPE type, void* detail, void* userdata) {
        auto ctx = static_cast<Context*>(userdata);

        switch (type) {
            case MD_BLOCK_H:
                on_exit_h(ctx, static_cast<MD_BLOCK_H_DETAIL*>(detail));
                break;
            case MD_BLOCK_P:
                on_exit_p(ctx);
                break;
            default:
                if (auto m = block_mappings.find(type); m != block_mappings.end())
                    ctx->html.append(m->second.exit);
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
        auto href = c->url_transformer.process({d->href.text, d->href.size});
        std::string_view title{d->title.text, d->title.size};

        if (title.empty()) {
            c->html.append(std::format("<a href='{}'>", escape(href)));
            return;
        }

        c->html.append(std::format(
            "<a href='{}' title='{}'>",
            escape(href),
            escape(title)));
    }

    void on_enter_footnote_ref(Context* c, const MD_SPAN_FOOTNOTE_REF_DETAIL* d) {
        c->html.append(std::format(
            "<sup><a"
                " class='footnote-reference'"
                " href='#footnote-{}'"
                " id='footnote-reference-{}-{}'"
            ">{}</a></sup>",
            d->id, d->id, d->ref_id, d->id));
    }

    void on_enter_img(Context* c, const MD_SPAN_IMG_DETAIL* d) {
        if (c->image_nesting_level++ != 0)
            return;

        auto src = c->url_transformer.process({d->src.text, d->src.size});

        // Leave the tag open because the succeeding text goes into `alt`.
        c->html.append(std::format("<img src='{}' alt='", escape(src)));
    }

    void on_leave_img(Context* c, const MD_SPAN_IMG_DETAIL* d) {
        if (--c->image_nesting_level != 0)
            return;

        if (d->title.size == 0) {
            c->html.append("'>");
            return;
        }

        std::string_view title{d->title.text, d->title.size};
        c->html.append(std::format("' title='{}'>", escape(title)));
    }

    int on_enter_span(MD_SPANTYPE type, void* detail, void* userdata) {
        auto ctx = static_cast<Context*>(userdata);

        // The title block cannot be formatted.
        if (ctx->in_title)
            return 0;

        // If inside an image, ignore everything except nested images.
        if (type != MD_SPAN_IMG && ctx->image_nesting_level > 0)
            return 0;

        switch (type) {
            case MD_SPAN_A:
                on_enter_a(ctx, static_cast<MD_SPAN_A_DETAIL*>(detail));
                break;
            case MD_SPAN_IMG:
                on_enter_img(ctx, static_cast<MD_SPAN_IMG_DETAIL*>(detail));
                break;
            case MD_SPAN_FOOTNOTE_REF:
                on_enter_footnote_ref(ctx, static_cast<MD_SPAN_FOOTNOTE_REF_DETAIL*>(detail));
                break;
            default:
                if (auto m = span_mappings.find(type); m != span_mappings.end())
                    ctx->html.append(m->second.enter);
                break;
        }

        return 0;
    }

    int on_leave_span(MD_SPANTYPE type, void* detail, void* userdata) {
        auto ctx = static_cast<Context*>(userdata);

        // The title block cannot be formatted.
        if (ctx->in_title)
            return 0;

        // If inside an image, ignore everything except images.
        if (type != MD_SPAN_IMG && ctx->image_nesting_level > 0)
            return 0;

        switch (type) {
            case MD_SPAN_IMG:
                on_leave_img(ctx, static_cast<MD_SPAN_IMG_DETAIL*>(detail));
                break;
            default:
                if (auto m = span_mappings.find(type); m != span_mappings.end())
                    ctx->html.append(m->second.exit);
                break;
        }

        return 0;
    }

    void on_break(Context* ctx, bool hard) {
        if (ctx->in_title) {
            ctx->title.append(" ");
            return;
        }

        if (ctx->in_first_paragraph)
            ctx->summary.append(" ");

        if (hard && ctx->image_nesting_level == 0)
            ctx->html.append("<br>");
        else
            ctx->html.append(" ");
    }

    void on_entity(Context* ctx, std::string_view name) {
        if (ctx->in_title) {
            auto value = resolve({name.data(), name.size()});
            ctx->title.append(value);
            return;
        }

        if (ctx->in_first_paragraph) {
            auto value = resolve({name.data(), name.size()});
            ctx->summary.append(value);
        }

        ctx->html.append(name);
    }

    void on_text(Context* ctx, std::string_view text) {
        if (ctx->in_title) {
            ctx->title.append(text);
            return;
        }

        if (ctx->in_first_paragraph)
            ctx->summary.append(text);

        ctx->html.append(escape(text));
    }

    int on_text(
        MD_TEXTTYPE type,
        const MD_CHAR* text,
        MD_SIZE size,
        void* userdata)
    {
        using namespace std::string_view_literals;
        auto ctx = static_cast<Context*>(userdata);

        switch (type) {
            case MD_TEXT_BR: on_break(ctx, true); break;
            case MD_TEXT_SOFTBR: on_break(ctx, false); break;
            case MD_TEXT_NULLCHAR: on_text(ctx, "\ufffd"sv); break;
            case MD_TEXT_ENTITY: on_entity(ctx, {text, size}); break;
            default: on_text(ctx, {text, size}); break;
        }

        return 0;
    }
}

MarkdownParser::MarkdownParser(const UrlTransformer& url_transformer)
    : url_transformer_(url_transformer)
{
    parser_ = {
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
}

ParsedMarkdown MarkdownParser::parse(std::string_view input) const {
    // A much smaller limit is enforced by musings::filesystem,
    // so this condition will never be true in the final program.
    // That broader scope should not be considered here, so enforce a limit:
    if (input.size() > std::numeric_limits<MD_SIZE>::max())
        throw std::length_error("input size is too large to parse");

    Context context {
        .url_transformer = url_transformer_,
    };

    if (md_parse(input.data(), input.size(), &parser_, &context) != 0) {
        error("The markdown file could not be parsed.")
            .field("document.title", context.title);
        throw std::runtime_error("markdown could not be parsed");
    }

    return ParsedMarkdown {
        .html = std::move(context.html),
        .title = std::move(context.title),
        .summary = std::move(context.summary),
    };
}
