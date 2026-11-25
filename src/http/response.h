#pragma once
#include <string>
#include <asio/awaitable.hpp>
#include "code.h"
#include "protocol.h"
#include "headers/allow.h"
#include "headers/connection.h"
#include "headers/content-length.h"
#include "headers/content-type.h"
#include "headers/location.h"

namespace musings::http {
    class Request;
    enum class ResponseHeader;
    class SocketWriter;

    struct ResponseHeaders {
        headers::AllowHeader allow;
        headers::ConnectionHeader connection;
        headers::ContentTypeHeader content_type;
        headers::LocationHeader location;

    private:
        friend class Response;

        /// @note This is set internally by `Response`.
        headers::ContentLengthHeader content_length;
    };

    class Response {
        bool closing_ = false;
        std::string body_;
    public:
        Protocol protocol = Protocol::HTTP_1_0;
        Code code = Code::OK;
        ResponseHeaders headers;

        // Creates a response compatible with a request.
        static Response for_request(const Request& request);

        /// Creates a response using HTTP/1.0.
        Response() = default;

        /// Set the body of the response.
        void body(std::string_view body) noexcept {
            body_ = body;
            headers.content_length = body.size();
        }

        /// Closes the connection after the response is sent.
        void close() { closing_ = true; }

        /// Whether the connection will be closed after the response is sent.
        bool closing() const { return closing_; }

        asio::awaitable<void> write(SocketWriter& socket) const;

    private:
        void write_start_line(std::ostringstream& out) const;
        void write_header(std::ostringstream& out, const headers::Header& header) const;
        void write_body(std::ostringstream& out) const;
    };
}
