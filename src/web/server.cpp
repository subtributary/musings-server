#include "server.h"

#include "response.h"
#include "../http/response.h"

using namespace musings::web;

musings::http::Response Server::handle(const http::Request& request) {
    auto route = std::ranges::find_if(handlers_, [](const Route& r) {
        return true;
    });
    if (route == handlers_.end())
        return NotFoundResponse().to_http_response();

    //
}
