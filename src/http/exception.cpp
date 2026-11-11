#include "exception.h"

#include <format>
#include <string>

#include "request.h"

using namespace musings::http;

namespace {
    // Create an HTTP/1.0 error response with text content.
    Response create_response(Code code, std::string_view text) {
        Response response;
        response.code(code);

        response.header(ResponseHeader::ContentType, "text/plain");
        std::string content_length = std::to_string(text.size());
        response.header(ResponseHeader::ContentLength, content_length);
        response.header(ResponseHeader::Connection, "close");

        response.body(text);
        return response;
    }
}

Response BadRequest::to_response() const {
    std::string content = std::format(
        "400 - Bad Request\r\n\r\n"
        "Error text: {}.\r\n",
        what());
    return create_response(Code::BadRequest, content);
}

Response ContentTooLong::to_response() const {
    std::string content =
        "413 - Content Too Long\r\n\r\n"
        "Request messages must have no content.\r\n";
    return create_response(Code::ContentTooLarge, content);
}

Response HeaderTooLong::to_response() const {
    std::string content = std::format(
        "431 - Request Header Fields Too Large\r\n\r\n"
        "A request header is too long. The maximum is {} octets.\r\n",
        Request::max_line_size);
    return create_response(Code::RequestHeaderFieldsTooLarge, content);
}

Response HeadersTooNumerous::to_response() const {
    std::string content = std::format(
        "431 - Request Header Fields Too Large\r\n\r\n"
        "There are too many request headers. The maximum is {}.\r\n",
        Request::max_header_count);
    return create_response(Code::RequestHeaderFieldsTooLarge, content);
}

Response MethodNotSupported::to_response() const {
    std::string content = std::format(
        "501 - Not Implemented\r\n\r\n"
        "The request method is not supported.\r\n");
    return create_response(Code::NotImplemented, content);
}

Response RequestTooLong::to_response() const {
    std::string content =
        "513 - Content Too Large\r\n\r\n"
        "All or part of the request message is too long.\r\n";
    return create_response(Code::ContentTooLarge, content);
}

Response TargetTooLong::to_response() const {
    std::string content = std::format(
        "414  - URI Too Long\r\n\r\n"
        "The request target is too long. The maximum is {} octets.\r\n",
        Request::max_target_size);
    return create_response(Code::URITooLarge, content);
}

Response UnsupportedProtocol::to_response() const {
    std::string content =
        "505 - HTTP Version Not Supported\r\n\r\n"
        // Don't list supported versions since reverse proxies can add to them.
        "The HTTP version of the request is not supported.\r\n";
    return create_response(Code::HTTPVersionNotSupported, content);
}

