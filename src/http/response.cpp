#include "response.h"

using namespace musings::http;

namespace {
    /// HTTP line ending
    constexpr auto EndLine = "\r\n";

    const std::map<Code, std::string> code_phrases {
        { Code::OK, "OK" },
        { Code::MovedPermanently, "Moved Permanently" },
        { Code::BadRequest, "Bad Request" },
        { Code::NotFound, "Not Found" },
        { Code::MethodNotAllowed, "Method Not Allowed" },
        { Code::ContentTooLarge, "Content Too Large" },
        { Code::URITooLarge, "URI Too Large" },
        { Code::UnsupportedMediaType, "Unsupported Media Type" },
        { Code::InternalServerError, "Internal Server Error" },
        { Code::NotImplemented, "Not Implemented" },
        { Code::HTTPVersionNotSupported, "HTTP Version Not Supported" },
    };

    const std::map<ResponseHeader, std::string> header_strings {
        { ResponseHeader::Allow, "Allow" },
        { ResponseHeader::ContentType, "Content-Type" },
        { ResponseHeader::ContentLength, "Content-Length" },
        { ResponseHeader::Location, "Location" },
    };

    const std::map<Protocol, std::string> protocol_strings {
        { Protocol::HTTP_1_0, "HTTP/1.0" },
        { Protocol::HTTP_1_1, "HTTP/1.1" },
    };

    std::string sanitize_header_value(std::string value) {
        std::erase_if(value, [](char c) {
            return c == '\r' || c == '\n';
        });
        return value;
    }
}

asio::awaitable<void> Response::write(asio::ip::tcp::socket& socket) const {
    // write to buffer
    asio::streambuf buffer;
    std::ostream out(&buffer);
    write(out);

    // write to socket
    co_await asio::async_write(socket, buffer, asio::use_awaitable);
}

void Response::write(std::ostream& out) const {
    out << protocol_strings.at(protocol_) << " "
        << static_cast<int>(code_) << " "
        << code_phrases.at(code_)
        << EndLine;

    for (const auto& [header, value] : headers_) {
        std::string header_phrase = header_strings.at(header);
        std::string sanitized_value = sanitize_header_value(value);
        out << header_phrase << ": " << sanitized_value << EndLine;
    }

    out << EndLine;

    out << body_;
}
