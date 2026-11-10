#pragma once
#include <asio.hpp>

namespace musings::http {
    /// Abstract class defining methods to write to a socket.
    class SocketWriter {
    public:
        virtual ~SocketWriter() = default;
        virtual asio::awaitable<void> write(std::string_view message) = 0;
    };

    /// Socket writer implementation for Asio sockets.
    class AsioSocketWriter : public SocketWriter {
        asio::ip::tcp::socket& socket_;
    public:
        explicit AsioSocketWriter(asio::ip::tcp::socket& socket);
        asio::awaitable<void> write(std::string_view message) override;
    };
}