#pragma once
#include <string>
#include <nlohmann/json.hpp>

namespace musings::i18n {
    enum class Direction {
        HorizontalLeftToRight, HorizontalRightToLeft,
        VerticalFromLeft,
    };

    enum class TextDirection {
        LeftToRight, RightToLeft,
        TopToBottom, BottomToTop,
    };

    NLOHMANN_JSON_SERIALIZE_ENUM(Direction, {
        {Direction::LTR, nullptr},
        {Direction::LTR, "ltr"},
        {Direction::RTL, "rtl"}
    })
}
