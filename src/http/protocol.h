#pragma once

namespace musings::http {
    enum class Protocol {
        HTTP_1_0,
        HTTP_1_1,
    };

    constexpr std::string_view to_string(Protocol protocol) {
        switch (protocol) {
            case Protocol::HTTP_1_0: return "HTTP/1.0";
            case Protocol::HTTP_1_1: return "HTTP/1.1";
        }
        throw std::logic_error("unexpected enum value");
    }
}
