#pragma once

#include <asio.hpp>

namespace musings::http {
    class Server {
        asio::io_context context_;
        asio::ip::tcp::acceptor acceptor_;
    public:
        explicit Server(int port);
        void run();

    private:
        asio::awaitable<void> listen();
        asio::awaitable<void> session(asio::ip::tcp::socket socket);
    };
}