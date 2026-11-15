#pragma once

/*
 * These are enums common to both requests and responses.
 */

namespace musings::http {
    enum class Code {
        OK = 200,

        MovedPermanently = 301,

        BadRequest = 400,
        NotFound = 404,
        MethodNotAllowed = 405,
        ContentTooLarge = 413,
        URITooLarge = 414,
        UnsupportedMediaType = 415,
        RequestHeaderFieldsTooLarge = 431,

        InternalServerError = 500,
        NotImplemented = 501,
        HTTPVersionNotSupported = 505
    };

    constexpr std::string_view to_string(Code code) noexcept {
        switch (code) {
            case Code::OK: return "OK";
            case Code::MovedPermanently: return "Moved Permanently";
            case Code::BadRequest: return "Bad Request";
            case Code::NotFound: return "Not Found";
            case Code::MethodNotAllowed: return "Method Not Allowed";
            case Code::ContentTooLarge: return "Content Too Large";
            case Code::URITooLarge: return "URI Too Large";
            case Code::UnsupportedMediaType: return "Unsupported Media Type";
            case Code::RequestHeaderFieldsTooLarge:
                return "Request Header Fields Too Large";
            case Code::InternalServerError: return "Internal Server Error";
            case Code::NotImplemented: return "Not Implemented";
            case Code::HTTPVersionNotSupported:
                return "HTTP Version Not Supported";
        }
        return "";
    }

    enum class Method {
        GET,
        HEAD,
    };

    enum class Protocol {
        HTTP_1_0,
        HTTP_1_1,
    };

    constexpr std::string_view to_string(Protocol protocol) noexcept {
        switch (protocol) {
            case Protocol::HTTP_1_0: return "HTTP/1.0";
            case Protocol::HTTP_1_1: return "HTTP/1.1";
        }
        return "";
    }
}