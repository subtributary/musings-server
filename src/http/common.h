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

    enum class Protocol {
        HTTP_1_0,
        HTTP_1_1,
    };
}