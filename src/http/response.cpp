#include "response.h"

#include "request.h"
#include "socket-writer.h"

using namespace musings::http;

namespace {
    /// HTTP line ending
    constexpr auto EndLine = "\r\n";
}

std::string_view musings::http::to_string(ResponseCode code) {
    switch (code) {
        case ResponseCode::Ok: return "OK";
        case ResponseCode::MovedPermanently: return "Moved Permanently";
        case ResponseCode::BadRequest: return "Bad Request";
        case ResponseCode::NotFound: return "Not Found";
        case ResponseCode::MethodNotAllowed: return "Method Not Allowed";
        case ResponseCode::ContentTooLarge: return "Content Too Large";
        case ResponseCode::URITooLarge: return "URI Too Large";
        case ResponseCode::UnsupportedMediaType:
            return "Unsupported Media Type";
        case ResponseCode::RequestHeaderFieldsTooLarge:
            return "Request Header Fields Too Large";
        case ResponseCode::InternalServerError:
            return "Internal Server Error";
        case ResponseCode::NotImplemented: return "Not Implemented";
        case ResponseCode::HTTPVersionNotSupported:
            return "HTTP Version Not Supported";
    }
    throw std::logic_error("unexpected enum value");
}

asio::awaitable<void> Response::write(SocketWriter& socket) const
{
    std::ostringstream out;

    write_start_line(out);

    write_header(out, headers.allow);
    write_header(out, headers.connection);
    write_header(out, headers.content_disposition);
    write_header(out, headers.content_length);
    write_header(out, headers.content_type);
    write_header(out, headers.location);
    out << EndLine;

    write_body(out);

    co_await socket.write(out.view());
}

void Response::bad_request(std::string_view message) {
    code = ResponseCode::BadRequest;
    body = message;
    headers.content_length = body.length();
    headers.content_type = "text/plain";
}

void Response::ok(std::string_view content, std::string_view content_type) {
    code = ResponseCode::Ok;
    body = content;
    headers.content_length = body.length();
    headers.content_disposition.set_for(content_type);
    headers.content_type = content_type;
}

void Response::options() {
    code = ResponseCode::Ok;
    headers.allow.add(headers::AllowHeader::Get);
    headers.allow.add(headers::AllowHeader::Head);
    headers.allow.add(headers::AllowHeader::Options);
}

void Response::redirect(std::string_view target) {
    code = ResponseCode::MovedPermanently;
    body = target;
    headers.content_length = body.length();
    headers.content_type = "text/plain";
    headers.location = target;
}

void Response::server_error(std::string_view message) {
    code = ResponseCode::InternalServerError;
    body = message;
    headers.content_length = body.length();
    headers.content_type = "text/plain";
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
    out << body;
}
