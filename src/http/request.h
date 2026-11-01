#pragma once
#include <asio.hpp>
#include <map>
#include <string>

#include "socket.h"

namespace musings::http {
    enum class Method {
        GET,
        HEAD,
    };

    enum class Protocol {
        HTTP_1_0,
        HTTP_1_1,
    };

    enum class RequestHeader {
        Accept,
        AcceptLanguage,
        Connection,
        ContentLength,      // Always 0 after the request is parsed.
        TransferEncoding,   // Does not matter after the request is parsed.
    };

    class Request {
        Method method_ = Method::GET;
        std::string target_;
        Protocol protocol_ = Protocol::HTTP_1_0;
        std::map<RequestHeader, std::string> headers_;
    public:
        static constexpr int max_line_size = 8192;
        static constexpr int max_header_count = 64;
        static constexpr int max_target_size = 8000;

        static asio::awaitable<Request> read(Socket& socket);

        Method method() const { return method_; }
        const std::string& target() const { return target_; }
        Protocol protocol() const { return protocol_; }

        /// Get a header's value, or "" if it is not set.
        ///
        /// WARNING:
        /// Header values are not validated and may be in an incorrect format.
        std::string_view header(RequestHeader key) const {
            if (auto v = headers_.find(key); v != headers_.end())
                return v->second;
            return "";
        }

    private:
        void header(RequestHeader key, std::string_view value);
        asio::awaitable<void> read_start_line(Socket& socket);
        asio::awaitable<void> read_headers(Socket& socket);
        asio::awaitable<void> read_body(Socket& socket);
    };
}
