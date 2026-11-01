#pragma once
#include <asio.hpp>

namespace musings::http {
    class Socket {
    public:
        virtual ~Socket() = default;
        virtual asio::awaitable<std::string> read_line() = 0;
    protected:
        std::string read_line(std::istream& in);
    };

    class AsioSocket : public Socket {
        asio::ip::tcp::socket& socket_;
        asio::streambuf buffer_;
    public:
        explicit AsioSocket(asio::ip::tcp::socket& socket, int buffer_size);
        asio::awaitable<std::string> read_line() override;
    };
}
