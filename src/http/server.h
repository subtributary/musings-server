#pragma once
#include <asio.hpp>

#include "middleware/connection.h"
#include "middleware/head.h"
#include "middleware/options.h"

namespace musings::shared {
    class Logger;
}

namespace musings::http {
    class AsioSocketWriter;
    class AsioSocketReader;
    class Middleware;
    class Request;
    class Response;

    struct RequiredMiddleware {
        middleware::Connection connection;
        middleware::Head head;
        middleware::Options options;
    };

    class Server {
        asio::io_context context_;
        asio::ip::tcp::acceptor acceptor_;
        Middleware* first_ = nullptr;
        RequiredMiddleware required = {};

    public:
        Server(std::string_view address, int port);
        virtual ~Server() = default;

        /// Handle a request directly.
        ///
        /// This is called for every request to create a response. Unit tests
        /// may call it to test the server outside the listening loop.
        Response handle(const Request& request) const;

        /// Listen for connections, and respond to requests on them.
        /// This function does not return.
        void run();

        /// Add middleware to the server.
        void use(Middleware* middleware);

        /// Add required middleware to the server:
        /// - Connection
        /// - Head
        /// - Options
        void use_required() {
            use(&required.connection);
            use(&required.head);
            use(&required.options);
        }

    private:
        asio::awaitable<void> listen();
        asio::awaitable<void> session(asio::ip::tcp::socket socket);
    };
}
