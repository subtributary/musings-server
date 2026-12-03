#include "options.h"

using namespace musings::http::middleware;

namespace {
    constexpr bool is_ok(musings::http::ResponseCode code) noexcept {
        return static_cast<int>(code) >= 200 && static_cast<int>(code) < 300;
    }
}

void Options::handle(Response& response, const Request& request) {
    if (request.method != RequestMethod::Options) {
        next(response, request);
        return;
    }

    if (request.target.raw() == "*") {
        // Call lower middleware to check for errors at the route.
        next(response, request);
        if (!is_ok(response.code))
            return;

        // Reset everything lower middleware might have changed.
        response.headers.content_length.clear();
        response.headers.content_type.clear();
        response.headers.location.clear();
        response.body.clear();
    }

    response.headers.allow.add(headers::AllowHeader::Get);
    response.headers.allow.add(headers::AllowHeader::Head);
    response.headers.allow.add(headers::AllowHeader::Options);
}
