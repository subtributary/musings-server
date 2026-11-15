#pragma once
#include <memory>

namespace musings::http {
    class Request;
    class Response;
}

namespace musings::http::middleware {
    /// Base class for server middleware.
    ///
    /// Middleware must be created via `Server::use` for use in a server, but
    /// it is still valid if created otherwise and can be used directly such as
    /// in unit tests.
    class Base {
        friend class Server;
        std::unique_ptr<Base> next_;

    public:
        virtual ~Base() = default;
        virtual void handle(Response& response, const Request& request) = 0;

    protected:
        void next(Response& response, const Request& request);
    };
}
