#pragma once
#include <asio.hpp>

namespace musings::http {
    class Request;
    class Response;

    typedef Response (*RequestHandler)(const Request& request);

    class Server {
        asio::io_context context_;
        asio::ip::tcp::acceptor acceptor_;
        RequestHandler handler_;

    public:
        explicit Server(int port, RequestHandler handler);
        void run();

    private:
        asio::awaitable<void> listen();
        asio::awaitable<void> session(asio::ip::tcp::socket socket);
    };
}
