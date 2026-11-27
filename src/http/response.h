#pragma once
#include <string>
#include <asio/awaitable.hpp>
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

    struct ResponseCode {
        enum Value {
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
            HTTPVersionNotSupported = 505
        };

    private:
        Value value_ = Ok;

    public:
        ResponseCode() = default;

        ResponseCode(Value value) : value_(value) {}

        bool operator==(const Value& other) const noexcept {
            return value_ == other;
        }

        bool error() const noexcept {
            return static_cast<int>(value_) < 200
                || static_cast<int>(value_) >= 400;
        }

        bool redirect() const noexcept {
            return static_cast<int>(value_) >= 300
                || static_cast<int>(value_) < 400;
        }

        std::string_view to_string() const noexcept;

        int value() const noexcept {
            return value_;
        }
    };

    struct ResponseHeaders {
        headers::AllowHeader allow;
        headers::ConnectionHeader connection;
        headers::ContentLengthHeader content_length;
        headers::ContentTypeHeader content_type;
        headers::LocationHeader location;
    };

    class Response {
        bool closing_ = false;

    public:
        Protocol protocol = Protocol::HTTP_1_0;
        ResponseCode code;
        ResponseHeaders headers;
        std::string body;

        /// Close the connection after the response is sent.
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
