#pragma once
#include <asio.hpp>
#include <map>
#include <string>

#include "common.h"

namespace musings::http {
    class SocketReader;

    enum class Method {
        GET,
        HEAD,
    };

    enum class RequestHeader {
        Accept,
        AcceptLanguage,
        Connection,
        ContentLength,      // Always 0 after the request is parsed.
        TransferEncoding,   // Does not matter after the request is parsed.
    };

    class Request {
        Method method_;
        std::string target_;
        Protocol protocol_;
        std::map<RequestHeader, std::string> headers_;

        Request() = default;

    public:
        static constexpr int max_line_size = 8192;
        static constexpr int max_header_count = 64;
        static constexpr int max_target_size = 8000;

        /// Read a socket and parse it into a Request object.
        /// If EOF, nothing is returned.
        static asio::awaitable<std::optional<Request>> read(SocketReader& socket);

        /// Create a request without headers.
        ///
        /// This is useful for unit tests that need a request object.
        Request(Method method, std::string_view target, Protocol protocol) :
            method_(method), target_(target), protocol_(protocol)
        {}

        /// Get a header's value. If it is unset, an empty string is returned.
        ///
        /// @warning Header values are not validated for correct formatting.
        std::string_view header(RequestHeader key) const {
            if (auto v = headers_.find(key); v != headers_.end())
                return v->second;
            return "";
        }

        Method method() const { return method_; }

        /// Whether the client has requested a persistent connection.
        bool persistent() const;

        Protocol protocol() const { return protocol_; }

        /// URI of the resource that is requested.
        const std::string& target() const { return target_; }

    private:
        void header(RequestHeader key, std::string_view value);
        asio::awaitable<void> read_start_line(SocketReader& socket);
        asio::awaitable<void> read_headers(SocketReader& socket);
        asio::awaitable<void> read_body(SocketReader& socket);
    };
}
