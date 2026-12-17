#pragma once
#include <asio/awaitable.hpp>
#include <asio/io_context.hpp>
#include <asio/ip/tcp.hpp>
#include <concepts>
#include <memory>
#include <string_view>
#include <utility>

#include "middleware/connection.h"
#include "middleware/head.h"
#include "middleware/normal-paths.h"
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

    class Server {
        asio::io_context context_;
        asio::ip::tcp::acceptor acceptor_;
        std::unique_ptr<Middleware> first_ = nullptr;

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
        ///
        /// A pointer to the middleware is returned.
        /// It is owned by the server and should not be deleted.
        /// It is valid until the server goes out of scope.
        template<typename T, typename... Args>
        requires std::constructible_from<T, Args...>
            && std::derived_from<T, Middleware>
        T* use(Args&&... args) {
            auto ptr = new T(std::forward<Args>(args)...);
            use(std::unique_ptr<T>(ptr));
            return ptr;
        }

        /// Add required middleware to the server:
        /// - Connection
        /// - Head
        /// - Options
        /// - Normal paths
        void use_required() {
            use<middleware::Connection>();
            use<middleware::Head>();
            use<middleware::Options>();
            use<middleware::NormalPaths>();
        }

    private:
        asio::awaitable<void> listen();
        asio::awaitable<void> session(asio::ip::tcp::socket socket);
        void use(std::unique_ptr<Middleware> middleware);
    };
}
