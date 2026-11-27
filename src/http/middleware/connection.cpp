#include "connection.h"

using namespace musings::http::middleware;

void Connection::handle(Response& response, const Request& request) {
    if (!request.persistent())
        response.close();

    next(response, request);

    response.headers.connection = request.persistent() && !response.closing()
        ? headers::ConnectionHeader::KeepAlive
        : headers::ConnectionHeader::Close;
}
