#include "sanity.h"

using namespace musings::http::middleware;

void Sanity::handle(Response& response, const Request& request) {
    // request:
    // - target is valid
    //
    // response:
    // - connection open/close set correctly
}
