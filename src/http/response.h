#pragma once
#include <map>
#include <string>
#include <asio/awaitable.hpp>

#include "enums.h"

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

    constexpr std::string_view to_string(ResponseHeader header) noexcept {
        switch (header) {
            case ResponseHeader::Allow: return "Allow";
            case ResponseHeader::Connection: return "Connection";
            case ResponseHeader::ContentLength: return "Content-Length";
            case ResponseHeader::ContentType: return "Content-Type";
            case ResponseHeader::Location: return "Location";
        }
        return "";
    }

    class Response {
        Protocol protocol_;
        Code code_;
        std::map<ResponseHeader, std::string> headers_;
        std::string body_;
        bool closing_ = false;

    public:
        // Creates a response compatible with a request.
        static Response for_request(const Request& request);

        /// Creates a response using HTTP/1.0.
        Response();

        void body(std::string_view value) { body_ = value; }

        /// Closes the connection after the response is sent.
        void close() { closing_ = true; }

        /// Whether the connection will be closed after the response is sent.
        bool closing() const { return closing_; }

        void code(Code code) { code_ = code; }

        /// Set a header's value.
        /// To remove a header, set it to an empty string.
        void header(ResponseHeader header, std::string value);

        asio::awaitable<void> write(SocketWriter& socket) const;
    };
}
