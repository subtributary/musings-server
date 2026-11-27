#include "exceptions.h"
#include <format>
#include <string>
#include "request.h"

using namespace musings::http;

namespace {
    // Create an HTTP/1.0 error response with text content.
    Response create_response(ResponseCode code, std::string_view text) {
        Response response;
        response.code = code;
        response.headers.content_type = "text/plain";
        response.headers.connection = headers::ConnectionHeader::Close;
        response.body = text;
        return response;
    }
}

Response BadRequest::to_response() const {
    std::string content = std::format(
        "400 - Bad Request\r\n\r\n"
        "Error details: {}.\r\n",
        what());
    return create_response(ResponseCode::BadRequest, content);
}

Response ContentTooLong::to_response() const {
    std::string content =
        "413 - Content Too Long\r\n\r\n"
        "Request messages must have no content.\r\n";
    return create_response(ResponseCode::ContentTooLarge, content);
}

Response HeaderTooLong::to_response() const {
    std::string content = std::format(
        "431 - Request Header Fields Too Large\r\n\r\n"
        "A request header is too long. The maximum is {} octets.\r\n",
        Request::max_line_size);
    return create_response(ResponseCode::RequestHeaderFieldsTooLarge, content);
}

Response HeadersTooNumerous::to_response() const {
    std::string content = std::format(
        "431 - Request Header Fields Too Large\r\n\r\n"
        "There are too many request headers. The maximum is {}.\r\n",
        Request::max_header_count);
    return create_response(ResponseCode::RequestHeaderFieldsTooLarge, content);
}

Response MethodNotSupported::to_response() const {
    std::string content = std::format(
        "501 - Not Implemented\r\n\r\n"
        "The request method is not supported.\r\n");
    return create_response(ResponseCode::NotImplemented, content);
}

Response RequestTooLong::to_response() const {
    std::string content =
        "513 - Content Too Large\r\n\r\n"
        "All or part of the request message is too long.\r\n";
    return create_response(ResponseCode::ContentTooLarge, content);
}

Response TargetTooLong::to_response() const {
    std::string content = std::format(
        "414  - URI Too Long\r\n\r\n"
        "The request target is too long. The maximum is {} octets.\r\n",
        Request::max_target_size);
    return create_response(ResponseCode::URITooLarge, content);
}

Response UnsupportedProtocol::to_response() const {
    std::string content =
        "505 - HTTP Version Not Supported\r\n\r\n"
        // Don't list supported versions since reverse proxies can add to them.
        "The HTTP version of the request is not supported.\r\n";
    return create_response(ResponseCode::HTTPVersionNotSupported, content);
}

