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
    };

    /// Request method is not supported.
    ///
    /// The server should respond with "501 Not Implemented".
    struct MethodNotSupported : BadRequest {
        MethodNotSupported() : BadRequest("method unknown") {}
    };

    /// Request message is too long for the buffer.
    /// The buffer should be set to a size of `max_message_size`.
    ///
    /// The server should respond with "413 Content Too Large".
    struct RequestTooLong : BadRequest {
        RequestTooLong() : BadRequest("request too long") {}
    };

    /// Request body is too long for the buffer.
    /// The body length is expected to always be 0.
    ///
    /// The server should respond with "413 Content Too Large".
    struct BodyTooLong : BadRequest {
        BodyTooLong() : BadRequest("request body too long") {}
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
