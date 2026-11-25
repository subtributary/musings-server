#include "accept-language.h"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <tuple>

using namespace musings::http::headers;

namespace {
    enum class MatchType {
        // The order matters because these are used in a comparison.
        None, Wildcard, Fallback, Prefix, Exact,
    };

    struct Match {
        float quality = 0.0f;
        MatchType type = MatchType::None;
        std::size_t specificity = 0;
        std::size_t preference = 0;

        bool operator>(const Match& b) const noexcept {
            auto at = std::tie(quality, type, specificity);
            auto bt = std::tie(b.quality, b.type, b.specificity);
            if (at > bt)
                return true;

            // Equal but preferred (because it's listed earlier).
            if (at == bt && preference < b.preference)
                return true;

            return false;
        }
    };

    std::string_view parent(std::string_view locale) noexcept {
        auto pos = locale.rfind('-');
        if (pos == std::string_view::npos)
            return {};

        locale = locale.substr(0, pos);

        // Remove any singleton at the end.
        pos = locale.rfind('-');
        if (pos != std::string_view::npos && locale.size() - pos == 2)
            locale = locale.substr(0, pos);

        return locale;
    }
}

void AcceptLanguageHeader::parse(std::string_view value) noexcept {
    for (const auto& v : split(value))
        values_.push_back(parse_value(v));

    // We'll need this sorted later, so do it now while we're mutable.
    std::ranges::sort(values_, {}, &Value::quality);
}

std::string_view AcceptLanguageHeader::choose(
    std::span<const std::string> options) noexcept
{
    assert(valid_);

    Match best;
    std::string_view result;

    for (std::string_view option : options) {
        if (option.empty())
            continue;

        Match direct; // Value equals option or is prefixed with option.
        Match fallback; // Option is prefixed with value.
        Match wildcard; // Value is *.

        // Find the best direct, fallback, and wildcard matches.
        for (std::size_t i = 0; i != values_.size(); ++i) {
            const auto& [locale, quality] = values_[i];
            if (locale.empty())
                continue;

            Match candidate {
                .quality = quality,
                .preference = i,
            };

            if (locale == "*") {
                candidate.type = MatchType::Wildcard;
                candidate.specificity = 0;
                if (candidate > wildcard)
                    wildcard = candidate;
            } else if (equal(locale, option)) {
                candidate.type = MatchType::Exact;
                candidate.specificity = locale.size();
                // For direct matches, specificity overrides quality.
                std::size_t cs = candidate.specificity;
                std::size_t ds = direct.specificity;
                if (cs > ds || (cs == ds && candidate > direct))
                    direct = candidate;
            } else if (has_prefix(option, locale)) {
                candidate.type = MatchType::Prefix;
                candidate.specificity = locale.size();
                // For direct matches, specificity overrides quality.
                std::size_t cs = candidate.specificity;
                std::size_t ds = direct.specificity;
                if (cs > ds || (cs == ds && candidate > direct))
                    direct = candidate;
            } else {
                candidate.type = MatchType::Fallback;
                // Progressively truncate the requested locale.
                for (auto p = parent(locale); !p.empty(); p = parent(p)) {
                    if (!has_prefix(option, p))
                        continue;
                    candidate.specificity = p.size();
                    if (candidate > fallback) {
                        fallback = candidate;
                        break;
                    }
                }
            }
        }

        const Match& match =
            direct.type != MatchType::None ? direct :
            fallback.type != MatchType::None ? fallback :
            wildcard;
        if (match > best) {
            best = match;
            result = option;
        }
    }

    return result;
}

bool AcceptLanguageHeader::has_prefix(
    std::string_view locale,
    std::string_view prefix) noexcept
{
    if (prefix.size() >= locale.size())
        return false;
    return locale[prefix.size()] == '-'
        && equal(prefix, locale.substr(0, prefix.size()));
}

AcceptLanguageHeader::Value AcceptLanguageHeader::parse_value(
    std::string_view value) noexcept
{
    auto semicolon_pos = value.find(';');

    // No quality specified, defaults to 1.0.
    if (semicolon_pos == std::string_view::npos)
        return {.locale{value}};

    // Invalid quality format
    auto pos = semicolon_pos;
    if (pos + 4 /* ";q=#" */ > value.length())
        valid_ = false;
    else if (std::tolower(value[++pos]) != 'q')
        valid_ = false;
    else if (value[++pos] != '=')
        valid_ = false;

    if (!valid_)
        return {};

    // Parse out the quality value.
    auto [q, valid] = to_float(value.substr(++pos));
    valid_ &= valid && q >= 0.0f && q <= 1.0f;
    return {.locale{value.substr(0, semicolon_pos)}, .quality = q};
}
