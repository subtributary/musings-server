#pragma once
#include <asio.hpp>

namespace musings::shared {
    class Logger;
}

namespace musings::http {
    class AsioSocketWriter;
    class AsioSocketReader;
    class Middleware;
    class Request;
    class Response;

    class Server {
        asio::io_context context_;
        asio::ip::tcp::acceptor acceptor_;
        Middleware* first_;

    public:
        explicit Server(int port);
        virtual ~Server() = default;

        void run();

        void use(Middleware* middleware);

    protected:
        virtual Response handle(const Request& request) = 0;

    private:
        asio::awaitable<void> listen();
        asio::awaitable<void> session(asio::ip::tcp::socket socket);
        asio::awaitable<void> session_loop(
            AsioSocketReader& reader,
            AsioSocketWriter& writer);
    };
}
