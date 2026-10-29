#include "response.h"

using namespace musings::http;

namespace {
    /// HTTP line ending
    constexpr auto EndLine = "\r\n";

    const std::map<ResponseCode, std::string> code_phrases {
        { ResponseCode::OK, "OK" },
        { ResponseCode::MovedPermanently, "Moved Permanently" },
        { ResponseCode::PermanentRedirect, "Permanent Redirect" },
        { ResponseCode::BadRequest, "Bad Request" },
        { ResponseCode::NotFound, "Not Found" },
        { ResponseCode::MethodNotAllowed, "Method Not Allowed" },
        { ResponseCode::ContentTooLarge, "Content Too Large" },
        { ResponseCode::URITooLarge, "URI Too Large" },
        { ResponseCode::UnsupportedMediaType, "Unsupported Media Type" },
        { ResponseCode::RequestHeaderFieldsTooLarge, "Request Header Fields Too Large" },
        { ResponseCode::InternalServerError, "Internal Server Error" },
        { ResponseCode::NotImplemented, "Not Implemented" },
        { ResponseCode::HTTPVersionNotSupported, "HTTP Version Not Supported" },
    };

    const std::map<ResponseHeader, std::string> header_phrases {
        { ResponseHeader::Allow, "Allow" },
        { ResponseHeader::ContentType, "Content-Type" },
        { ResponseHeader::ContentLength, "Content-Length" },
        { ResponseHeader::Location, "Location" },
    };

    std::string sanitize_header_value(std::string value) {
        std::erase_if(value, [](char c) {
            return c == '\r' || c == '\n';
        });
        return value;
    }
}

void Response::write(asio::ip::tcp::socket& socket) const {
    asio::streambuf buffer;
    std::ostream out(&buffer);
    write(out);
    asio::write(socket, buffer);
}

void Response::write(std::ostream& out) const {
    out << "HTTP/1.1 "
        << static_cast<int>(code_) << " "
        << code_phrases.at(code_)
        << EndLine;

    for (const auto& [header, value] : headers_) {
        std::string header_phrase = header_phrases.at(header);
        std::string sanitized_value = sanitize_header_value(value);
        out << header_phrase << ": " << sanitized_value << EndLine;
    }

    out << EndLine;

    out << body_;
}
