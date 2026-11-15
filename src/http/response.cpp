#include "response.h"

#include "common.h"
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
    response.protocol_ = request.protocol();
    return response;
}

Response::Response() :
    protocol_(Protocol::HTTP_1_0),
    code_(Code::OK)
{}

void Response::header(ResponseHeader header, std::string value) {
    if (value.empty())
        headers_.erase(header);
    else
        headers_[header] = std::move(value);
}

asio::awaitable<void> Response::write(SocketWriter& socket) const {
    std::ostringstream out;

    out << to_string(protocol_) << " "
        << static_cast<int>(code_) << " "
        << to_string(code_)
        << EndLine;
    for (const auto& [header, value] : headers_) {
        std::string sanitized_value = sanitize_header_value(value);
        out << to_string(header) << ": " << sanitized_value << EndLine;
    }
    out << EndLine;
    out << body_;

    co_await socket.write(out.view());
}
