#include "server.h"

#include "../http/response.h"

using namespace musings::web;

void Server::use(const Middleware& middleware) {
    middlewares_.push_back(middleware);
}

musings::http::Response Server::handle(const http::Request& request) {
    auto response = http::Response::for_request(request);

    MiddlewareContext context(request, response, middlewares_.begin());
    context.next(request, response);

    for (auto m = middlewares_.begin(); m != middlewares_.end(); ++m) {
        m->handle(response, request);
    }

    return response;
}
