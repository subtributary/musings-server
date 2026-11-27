#include "head.h"

using namespace musings::http::middleware;

void Head::handle(Response& response, const Request& request) {
    next(response, request);

    if (request.method == RequestMethod::Head)
        response.body.clear();
}
