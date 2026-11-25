#pragma once

namespace musings::http {
    class Request;
    class Response;

    /// Base class for server middleware.
    class Middleware {
        friend class Server;
        Middleware* next_;

    public:
        virtual ~Middleware() = default;
        virtual void handle(Response& response, const Request& request) = 0;

    protected:
        void next(Response& response, const Request& request) {
            if (next_ == nullptr)
                return;
            next_->handle(response, request);
        }
    };
}