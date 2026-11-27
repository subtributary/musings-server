#include "response.h"

#include "request.h"
#include "socket-writer.h"

using namespace musings::http;

namespace {
    /// HTTP line ending
    constexpr auto EndLine = "\r\n";
}

std::string_view ResponseCode::to_string() const noexcept {
    switch (value_) {
        case Ok: return "OK";
        case MovedPermanently: return "Moved Permanently";
        case BadRequest: return "Bad Request";
        case NotFound: return "Not Found";
        case MethodNotAllowed: return "Method Not Allowed";
        case ContentTooLarge: return "Content Too Large";
        case URITooLarge: return "URI Too Large";
        case UnsupportedMediaType: return "Unsupported Media Type";
        case RequestHeaderFieldsTooLarge:
            return "Request Header Fields Too Large";
        case InternalServerError: return "Internal Server Error";
        case NotImplemented: return "Not Implemented";
        case HTTPVersionNotSupported: return "HTTP Version Not Supported";
        default:
            throw std::logic_error("unexpected enum value");
    }
}

asio::awaitable<void> Response::write(SocketWriter& socket) const
{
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
        << code.value() << " "
        << code.to_string()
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
    out << body;
}
