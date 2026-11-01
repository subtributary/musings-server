#pragma once
#include <exception>

#include "response.h"

namespace musings::http {
    /// Request message cannot be parsed.
    ///
    /// Unless a derived exception provides more specificity,
    /// the server should respond with "400 Bad Request".
    struct BadRequest : std::runtime_error {
        BadRequest() : BadRequest("request cannot be parsed") {}
        explicit BadRequest(const std::string &what) :
            std::runtime_error(what)
        {}
        //virtual Response to_response() const;
    };

    /// Request content length is greater than 0.
    /// The body may be longer, but it must evaluate to a length of 0.
    ///
    /// The server should respond with "413 Content Too Large".
    struct ContentTooLong : BadRequest {
        ContentTooLong() : BadRequest("request content too long") {}
    };

    /// Request header field is too long.
    ///
    /// The server should respond with "431 Request Header Fields Too Large".
    struct HeaderTooLong : BadRequest {
        HeaderTooLong() : BadRequest("header too long") {}
    };

    /// Request header fields are too numerous.
    ///
    /// The server should respond with "431 Request Header Fields Too Large".
    struct HeadersTooNumerous : BadRequest {
        HeadersTooNumerous() : BadRequest("headers too numerous") {}
    };

    /// Request method is not supported.
    ///
    /// The server should respond with "501 Not Implemented".
    struct MethodNotSupported : BadRequest {
        MethodNotSupported() : BadRequest("method unknown") {}
    };

    /// Request message is too long for the buffer.
    ///
    /// The server should respond with "413 Content Too Large".
    struct RequestTooLong : BadRequest {
        RequestTooLong() : BadRequest("request too long") {}
    };

    /// Request target is longer than `max_target_size`.
    ///
    /// The server should respond with "414 URI Too Long".
    struct TargetTooLong : BadRequest {
        TargetTooLong() : BadRequest("URI too long") {}
    };

    /// Request protocol is not supported.
    ///
    /// The server should respond with "505 HTTP Version Not Supported".
    struct UnsupportedProtocol : BadRequest {
        UnsupportedProtocol() : BadRequest("protocol not supported") {}
    };
}
