#pragma once
#include "../http/middleware.h"

namespace musings::http {
    class Request;
    class Response;
}

namespace musings::web {
    class Route {
        friend class Router;
        std::unique_ptr<Route> next_;

    public:
        virtual ~Route() = default;

        bool handle(http::Response& response, const http::Request& request) {
            // Split flow by method to ensure routes handle all methods.
            switch (request.method) {
                case http::RequestMethod::Get:
                    return handle_get(response, request);
                case http::RequestMethod::Head:
                    return handle_head(response, request);
                case http::RequestMethod::Options:
                    return handle_options(response, request);
            }
            assert("unexpected enum value");
            return false;
        }

    protected:
        virtual bool handle_get(
            http::Response& response,
            const http::Request& request) = 0;
        virtual bool handle_head(
            http::Response& response,
            const http::Request& request) = 0;
        virtual bool handle_options(
            http::Response& response,
            const http::Request& request) = 0;
    };
}
