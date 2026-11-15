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
        std::unique_ptr<Middleware> first_;

    public:
        explicit Server(int port);
        virtual ~Server() = default;

        void run();

        template<typename T, typename... Args>
        void use(Args&&... args) {
            use(std::make_unique<T>(std::forward<Args>(args)...));
        }

    protected:
        virtual Response handle(const Request& request) = 0;

    private:
        asio::awaitable<void> listen();
        asio::awaitable<void> session(asio::ip::tcp::socket socket);
        asio::awaitable<void> session_loop(
            AsioSocketReader& reader,
            AsioSocketWriter& writer);

        void use(std::unique_ptr<Middleware>&& middleware);
    };
}
