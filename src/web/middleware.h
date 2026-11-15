#pragma once
#include <memory>
#include <vector>

namespace musings::http {
    class Response;
    class Request;
}

namespace musings::web {
    class Middleware;

    class MiddlewareContext {
        const http::Request& request_;
        http::Response& response_;
        std::vector<Middleware>::iterator next_;

    public:
        MiddlewareContext(
            const http::Request& request,
            http::Response& response,
            std::vector<Middleware>::iterator next) :
            request_(request), response_(response), next_(next)
        {}

        const http::Request& request() const { return request_; }
        http::Response& response() { return response_; }
        void next();
    };

    class Middleware {
    public:
        virtual ~Middleware() = default;
        void handle(const MiddlewareContext& context);
    };
}
