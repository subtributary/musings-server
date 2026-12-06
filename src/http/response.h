#pragma once
#include <string>
#include <asio/awaitable.hpp>
#include "protocol.h"
#include "headers/allow.h"
#include "headers/connection.h"
#include "headers/content-disposition.h"
#include "headers/content-length.h"
#include "headers/content-type.h"
#include "headers/location.h"

namespace musings::http {
    class Request;
    enum class ResponseHeader;
    class SocketWriter;

    enum class ResponseCode {
        Ok = 200,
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
        HTTPVersionNotSupported = 505,
    };

    std::string_view to_string(ResponseCode code);

    struct ResponseHeaders {
        headers::AllowHeader allow;
        headers::ConnectionHeader connection;
        headers::ContentDisposition content_disposition;
        headers::ContentLengthHeader content_length;
        headers::ContentTypeHeader content_type;
        headers::LocationHeader location;
    };

    class Response {
        bool closing_ = false;

    public:
        Protocol protocol = Protocol::HTTP_1_0;
        ResponseCode code = ResponseCode::Ok;
        ResponseHeaders headers;
        std::string body;

        /// Close the connection after the response is sent.
        void close() noexcept { closing_ = true; }

        /// Whether the connection will be closed after the response is sent.
        bool closing() const noexcept { return closing_; }

        asio::awaitable<void> write(SocketWriter& socket) const;

        /* response helper functions: */

        void bad_request(std::string_view message);
        void ok(std::string_view content, std::string_view content_type);
        void options();
        void redirect(std::string_view target);
        void server_error(std::string_view message);

    private:
        void write_start_line(std::ostringstream& out) const;
        void write_header(std::ostringstream& out, const headers::Header& header) const;
        void write_body(std::ostringstream& out) const;
    };
}
