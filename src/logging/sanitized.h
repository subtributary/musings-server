#pragma once
#include <format>
#include <string_view>

namespace musings::logging {
    struct Sanitized : std::string_view {};
}

template<>
struct std::formatter<musings::logging::Sanitized> {
    template <typename ParseContext>
    constexpr auto parse(ParseContext& ctx) {
        return ctx.begin();
    }

    template <typename FmtContext>
    auto format(musings::logging::Sanitized s, FmtContext& ctx) const {
        auto out = ctx.out();
        for (unsigned char c : s) {
            switch (c) {
                case '\t': out = std::format_to(out, "\\t"); break;
                case '\n': out = std::format_to(out, "\\n"); break;
                case '\r': out = std::format_to(out, "\\r"); break;
                case '\\': out = std::format_to(out, "\\\\"); break;
                default:
                    if (c < 0x20 || c >= 0x7f)
                        out = std::format_to(out, "\\x{:02x}", c);
                    else
                        *out++ = static_cast<char>(c);
                    break;
            }
        }
        return out;
    }
};
