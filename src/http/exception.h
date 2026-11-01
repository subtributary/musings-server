#pragma once
#include <stdexcept>

#include "response.h"

namespace musings::http {
    /// Request message cannot be parsed.
    ///
    /// This exception (and its derivatives) should not be used outside of
    /// request parsing, because they do not consider the request message when
    /// generating a response.
    ///
    /// Unless a derived exception provides more specificity,
    /// the server should respond with "400 Bad Request".
    struct BadRequest : std::runtime_error {
        BadRequest() : BadRequest("request cannot be parsed") {}

        explicit BadRequest(const std::string &what) :
            std::runtime_error(what)
        {}

        /// Create a response to the bad request.
        ///
        /// (RFC 9112 §2.3) The response uses HTTP/1.0 since the request cannot
        /// be parsed, and we suspect the client incorrectly implements the
        /// HTTP specification.
        ///
        /// The response contains a body regardless of the request method. This
        /// deviates from RFC 9110 §15.5 and §15.6, but this should be harmless
        /// since the response should be closed afterwards.
        virtual Response to_response() const;
    };

    /// Request content length is greater than 0.
    /// The body may be longer, but it must evaluate to a length of 0.
    ///
    /// The server should respond with "413 Content Too Large".
    struct ContentTooLong : BadRequest {
        ContentTooLong() : BadRequest("request content too long") {}
        Response to_response() const override;
    };

    /// Request header field is too long.
    ///
    /// The server should respond with "431 Request Header Fields Too Large".
    struct HeaderTooLong : BadRequest {
        HeaderTooLong() : BadRequest("header too long") {}
        Response to_response() const override;
    };

    /// Request header fields are too numerous.
    ///
    /// The server should respond with "431 Request Header Fields Too Large".
    struct HeadersTooNumerous : BadRequest {
        HeadersTooNumerous() : BadRequest("headers too numerous") {}
        Response to_response() const override;
    };

    /// Request method is not supported.
    ///
    /// The server should respond with "501 Not Implemented".
    struct MethodNotSupported : BadRequest {
        MethodNotSupported() : BadRequest("method unknown") {}
        Response to_response() const override;
    };

    /// Request message is too long for the buffer.
    ///
    /// The server should respond with "413 Content Too Large".
    struct RequestTooLong : BadRequest {
        RequestTooLong() : BadRequest("request too long") {}
        Response to_response() const override;
    };

    /// Request target is longer than `max_target_size`.
    ///
    /// The server should respond with "414 URI Too Long".
    struct TargetTooLong : BadRequest {
        TargetTooLong() : BadRequest("URI too long") {}
        Response to_response() const override;
    };

    /// Request protocol is not supported.
    ///
    /// The server should respond with "505 HTTP Version Not Supported".
    struct UnsupportedProtocol : BadRequest {
        UnsupportedProtocol() : BadRequest("protocol not supported") {}
        Response to_response() const override;
    };
}
