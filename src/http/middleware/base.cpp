#include "base.h"

using namespace musings::http::middleware;

void Base::next(Response& response, const Request& request) {
    if (next_ == nullptr)
        return;
    next_->handle(response, request);
}
