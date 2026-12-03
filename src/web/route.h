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

        virtual bool handle(
            http::Response& response,
            const http::Request& request) = 0;
    };
}
