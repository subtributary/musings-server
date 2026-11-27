#include "options.h"

using namespace musings::http::middleware;

void Options::handle(Response& response, const Request& request) {
    if (request.method != RequestMethod::Options) {
        next(response, request);
        return;
    }

    if (request.target != "*") {
        // Call lower middleware to check for errors at the route.
        next(response, request);
        if (response.code.error())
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
