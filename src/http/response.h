#pragma once
#include <string>

#include "request.h"
#include "socket-writer.h"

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

    enum class ResponseHeader {
        Allow,
        Connection,
        ContentLength,
        ContentType,
        Location,
    };

    class Response {
        Protocol protocol_ = Protocol::HTTP_1_0;
        Code code_ = Code::OK;
        std::map<ResponseHeader, std::string> headers_;
        std::string body_;

    public:
        /// Creates a response using HTTP/1.0.
        Response() = default;

        // Creates a response compatible with a request.
        explicit Response(const Request& request) :
            protocol_(request.protocol())
        {}

        void body(std::string_view value) { body_ = value; }

        void code(Code code) { code_ = code; }

        /// Set a header's value.
        /// To remove a header, set it to an empty string.
        void header(ResponseHeader header, std::string value) {
            headers_[header] = std::move(value);
        }

        asio::awaitable<void> write(SocketWriter& socket) const;
    };
}
