#include "response.h"

#include "request.h"
#include "socket-writer.h"

using namespace musings::http;

namespace {
    /// HTTP line ending
    constexpr auto EndLine = "\r\n";

    std::string sanitize_header_value(std::string value) {
        std::erase_if(value, [](char c) {
            return c == '\r' || c == '\n';
        });
        return value;
    }
}

Response Response::for_request(const Request& request) {
    Response response;
    response.protocol = request.protocol;
    return response;
}

asio::awaitable<void> Response::write(SocketWriter& socket) const {
    std::ostringstream out;

    write_start_line(out);

    write_header(out, headers.allow);
    write_header(out, headers.connection);
    write_header(out, headers.content_length);
    write_header(out, headers.content_type);
    write_header(out, headers.location);
    out << EndLine;

    write_body(out);

    co_await socket.write(out.view());
}

void Response::write_start_line(std::ostringstream& out) const {
    out << to_string(protocol) << " "
        << static_cast<int>(code) << " "
        << to_string(code)
        << EndLine;
}

void Response::write_header(
    std::ostringstream& out,
    const headers::Header& header) const
{
    if (header.empty())
        return;
    header.write(out);
}

void Response::write_body(std::ostringstream& out) const {
    out << body_;
}
