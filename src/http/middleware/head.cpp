#include "head.h"

#include "../enums.h"
#include "../request.h"
#include "../response.h"

using namespace musings::http::middleware;

void Head::handle(Response& response, const Request& request) {
    if (request.method() == Method::HEAD)
        response.body("");
}
