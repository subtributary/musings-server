#include "router.h"

using namespace musings::web;

void Router::handle(http::Response& response, const http::Request& request) {
    // Go through our routes in order until one of them handles it.
    for (Route* r = first_.get(); r != nullptr; r = r->next_.get()) {
        if (r->handle(response, request))
            return;
    }

    response.code = http::ResponseCode::NotFound;
    response.body = "The file or resource does not exist.";
    response.headers.content_length = response.body.size();
    response.headers.content_type = "text/plain";
}

void Router::add(std::unique_ptr<Route> route) {
    if (first_ == nullptr) {
        first_ = std::move(route);
        return;
    }

    // There aren't many routes, so a linear search for the end is fine.
    Route* last = first_.get();
    while (last->next_ != nullptr)
        last = last->next_.get();

    last->next_ = std::move(route);
}
