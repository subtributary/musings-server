#pragma once
#include <asio.hpp>
#include <map>
#include <string>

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
        ContentLength,
    };

    class Request {
        Method method_;
        std::string target_;
        Protocol protocol_;
        std::map<RequestHeader, std::string> headers_;

        Request() = default;
    public:
        static constexpr int max_message_size = 8192;
        static constexpr int max_target_size = 8000;

        /// Create a request by reading a socket through a buffer.
        ///
        /// The next request may be partially read and left in the buffer, so
        /// use the same buffer for every request on the socket. Additionally,
        /// set the buffer capacity to `max_message_size`.
        static asio::awaitable<Request> read(
            asio::ip::tcp::socket& socket,
            asio::streambuf& buffer);

        /// Create a request by reading from a stream.
        ///
        /// WARNING:
        /// This constructor does not limit the message size, so it must only
        /// be used with trusted input.
        static Request read(std::istream& in);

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
        void read(std::string_view message);
        void parse_start_line(std::string_view line);
        void parse_header_line(std::string_view line);
        int content_length() const;
    };
}
