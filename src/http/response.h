#pragma once
#include <map>
#include <string>
#include <asio/awaitable.hpp>

#include "common.h"

namespace musings::http {
    class Request;
    class SocketWriter;

    enum class ResponseHeader {
        Allow,
        Connection,
        ContentLength,
        ContentType,
        Location,
    };

    class Response {
        Protocol protocol_;
        Code code_;
        std::map<ResponseHeader, std::string> headers_;
        std::string body_;

    public:
        /// Creates a response using HTTP/1.0.
        Response();

        // Creates a response compatible with a request.
        explicit Response(const Request& request);

        void body(std::string_view value) { body_ = value; }

        void code(Code code) { code_ = code; }

        /// Set a header's value.
        /// To remove a header, set it to an empty string.
        void header(ResponseHeader header, std::string value);

        asio::awaitable<void> write(SocketWriter& socket) const;
    };
}
