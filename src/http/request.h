#pragma once
#include <asio/awaitable.hpp>
#include <map>
#include <optional>
#include <string>
#include <string_view>

#include "uri.h"
#include "headers/accept-language.h"
#include "headers/connection.h"
#include "headers/content-length.h"
#include "headers/transfer-encoding.h"

namespace musings::http {
    enum class Protocol;
    class SocketReader;

    struct RequestHeaders {
        headers::AcceptLanguageHeader accept_language;
        headers::ConnectionHeader connection;
        headers::ContentLengthHeader content_length;
        headers::TransferEncodingHeader transfer_encoding;
    };

    enum class RequestMethod {
        Get, Head, Options,
    };

    constexpr std::string_view to_string(RequestMethod method) {
        switch (method) {
            case RequestMethod::Get: return "GET";
            case RequestMethod::Head: return "HEAD";
            case RequestMethod::Options: return "OPTIONS";
        }
        assert("unexpected enum value");
        return "";
    }

    class Request {
    public:
        static constexpr int max_header_count = 64;
        static constexpr int max_line_size = 8192;
        static constexpr int max_target_size = 8000;

        RequestMethod method;
        Uri target;
        Protocol protocol;
        RequestHeaders headers;

        /// Read a socket and parse it into a Request object.
        /// If EOF, nothing is returned.
        static asio::awaitable<std::optional<Request>> read(SocketReader& socket);

        /// Whether the client has requested a persistent connection.
        bool persistent() const;

    private:
        void parse_method(std::string_view raw);
        void parse_target(std::string_view raw);
        void parse_protocol(std::string_view raw);

        asio::awaitable<void> read_start_line(SocketReader& socket);
        asio::awaitable<void> read_headers(SocketReader& socket);
        asio::awaitable<void> read_body(SocketReader& socket);
    };
}
