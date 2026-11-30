#pragma once
#include <string>
#include <nlohmann/json.hpp>

namespace musings::i18n {
    enum class TextLocation {
        TopLeft,
    };

    enum class TextDirection {
        Up, Down, Left, Right,
    };

    struct LocaleConfig {
        TextLocation text_start;
        TextDirection text_direction;
    };

    enum class Direction {
        LTR, RTL,
    };

    NLOHMANN_JSON_SERIALIZE_ENUM(Direction, {
        {Direction::LTR, nullptr},
        {Direction::LTR, "ltr"},
        {Direction::RTL, "rtl"}
    })

    enum class WritingMode {
        HorizontalTB, VerticalLR, VerticalRL,
    };

    NLOHMANN_JSON_SERIALIZE_ENUM(WritingMode, {
        {WritingMode::HorizontalTB, nullptr},
        {WritingMode::HorizontalTB, "horizontal-tb"},
        {WritingMode::VerticalLR, "vertical-lr"},
        {WritingMode::VerticalRL, "vertical-rl"}
    })

    struct LocaleConfig {
        /// Locale tag name as defined by BCP 47.
        std::string tag;

        std::u8string native_name;

        Direction direction;

        WritingMode writing_mode;

        /// Date format as used with `std::format`.
        std::string date_format = "yyyy-MM-dd";

        /// Digits from 0 to 9.
        /// Used for digit substitution.
        std::u8string digits;
    };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Locale,
        native_name, direction, writing_mode, date_format, digits)
}
