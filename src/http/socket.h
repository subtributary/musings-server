#pragma once
#include <asio.hpp>

namespace musings::http {
    class Socket {
    public:
        virtual ~Socket() = default;
        virtual explicit operator bool() const = 0;
        virtual asio::awaitable<std::string> read_line() = 0;
        virtual asio::awaitable<void> write(std::string_view message) = 0;
    protected:
        std::string read_line(std::istream& in);
    };

    class AsioSocket : public Socket {
        asio::ip::tcp::socket& socket_;
        asio::streambuf buffer_;
    public:
        explicit AsioSocket(asio::ip::tcp::socket& socket, int buffer_size);
        explicit operator bool() const override { return socket_.is_open(); }
        asio::awaitable<std::string> read_line() override;
        asio::awaitable<void> write(std::string_view message) override;
    };
}
