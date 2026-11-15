#pragma once
#include <memory>

namespace musings::http::middleware {
    class Request;
    class Response;

    /// Base class for server middleware.
    ///
    /// Middleware must be created via `Server::use` for use in a server, but
    /// it is still valid if created otherwise and can be used directly such as
    /// in unit tests.
    class Middleware {
        friend class Server;
        std::unique_ptr<Middleware> next_;

    public:
        virtual ~Middleware() = default;
        virtual void handle(Response& response, const Request& request) = 0;

    protected:
        void next(Response& response, const Request& request);
    };
}
